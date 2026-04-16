/**
 * @file main.c
 *
 * @brief Implements a graph-based traversal program using breadth-first search.
 *
 * This program reads a CSV file containing city connections and distances, constructs a graph,
 * and performs a breadth-first traversal starting from a specified city.
 * The results are written to an output file.
 *
 * Features:
 * - Graph representation using a hash table.
 * - Breadth-first traversal starting from a given node.
 * - Case-insensitive string comparison.
 * - Underscore replacement in city names.
 *
 * Usage:
 * ```sh
 * main <input_file.csv> <start_city> <output_file>
 * ```
 *
 * Example:
 * ```sh
 * main cities.csv Rome output.txt
 * ```
 *
 * @note City names in the CSV file may contain spaces, while command-line arguments must use underscores.
 *
 * @see graph.h, hash_table.h, queue.h
 * @authors
 * Davide Giaccherini, Francesco Gaia
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include "../include/graph.h"
#include "../ex3/include/hash_table.h"
#include "../include/queue.h"

#define MAX_LENGHT 257 ///< Maximum length of a city name, including null terminator.

int compare(const void* node1, const void* node2);
unsigned long hash (const void* node);
void printHelp();
void remove_underscore(char *str);
void populateGraph(Graph gr, FILE* f_in);
void** breadth_first_visit(Graph gr, void* start, int (*compare)(const void*, const void*), unsigned long (*hash)(const void*));
void dump_visit(void** breadth_visit, FILE* f_out);

/**
 * @brief Main function of the program.
 *
 * This function processes command-line arguments, reads the input CSV file,
 * constructs a graph, and performs a breadth-first traversal starting from a given city.
 * The results are written to an output file.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 *        - `argv[1]`: Path to the input CSV file.
 *        - `argv[2]`: Starting city for the traversal (underscores instead of spaces).
 *        - `argv[3]`: Path to the output file.
 *
 * @return 0 on successful execution, exits with an error code otherwise.
 */
int main(int argc, char* argv[]){
    
    if(argc == 4){
        FILE* f_in = fopen(argv[1], "r");
        if(!f_in){
            fprintf(stderr, "Error opening input file\n");
            exit(1);
        }
        FILE* f_out = fopen(argv[3], "w");
        if(!f_out){
            fprintf(stderr, "Error opening output file\n");
            exit(1);
        }
        Graph gr = graph_create(1, 0, compare, hash);
        if(gr){
            populateGraph(gr, f_in);
            fclose(f_in);
            remove_underscore(argv[2]);
            void** breadth_visit = breadth_first_visit(gr,argv[2],compare,hash);
            if(breadth_visit){
                dump_visit(breadth_visit, f_out);
            }else
                printf("Comune non trovato\n");
            fclose(f_out);
        }else{
            fprintf(stderr, "Error in memory allocation for graph\n");
            exit(1);
        }
        
    }else{
        if(argc == 2 && strcmp(argv[1],"-help")==0){
            printHelp();
        }else{
            fprintf(stderr, "Wrong arguments\n");
            exit(1);
        }
    }
    return 0;
}
/**
 * @brief Compares two nodes (city names) in a case-insensitive manner.
 *
 * @param node1 Pointer to the first city name.
 * @param node2 Pointer to the second city name.
 * @return 1 if the names are equal, 0 otherwise.
 */
int compare(const void* node1, const void* node2){
    int ret = 0;
    char* n1 = (char*)node1;
    char* n2 = (char*)node2;
    
    if(strcasecmp(n1,n2) == 0)
        ret = 1;
    return ret;
}
/**
 * @brief Computes a hash value for a given city name using the DJB2 (Bernstain) algorithm.
 *
 * @param node Pointer to the city name.
 * @return Hash value of the string.
 */
unsigned long hash(const void* node) {
    const char* str = (const char*)node;
    unsigned long hash = 5381;
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + tolower(c);
    }

    return hash;
}
/**
 * @brief Prints usage instructions for the program.
 */
void printHelp() {
    printf("Usage: main input_file.csv start_city output_file\n\n");
    printf("This program reads a CSV file containing city connections and distances,\n");
    printf("builds a graph, and performs a breadth-first visit starting from a given city.\n");
    printf("Results are written to the specified output file, with one city per line.\n\n");
    printf("Input file format:\n");
    printf("  Each line of the CSV file must contain three fields:\n");
    printf("  city1, city2, distance_in_meters\n");
    printf("  Example:\n");
    printf("  Rome, Milan, 570000.2345\n");
    printf("  Milan, Turin, 140000.2345\n\n");
    printf("Arguments:\n");
    printf("  input_file.csv    Path to the input CSV file.\n");
    printf("  start_city        The starting city for the traversal. If the city name\n");
    printf("                    contains spaces, use underscores (e.g., 'villa_bertolli').\n");
    printf("  output_file       Path to the output file where results will be written.\n\n");
    printf("Output format:\n");
    printf("  Each visited city will be printed on a new line in the output file.\n\n");
    printf("Notes:\n");
    printf("  - City names in the CSV file may contain spaces.\n");
    printf("  - City names in the command line must use underscores instead of spaces.\n");
}
/**
 * @brief Replaces underscores in a string with spaces.
 *
 * @param str The string to be modified.
 */
void remove_underscore(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '_') {
            str[i] = ' ';
        }
    }
}
/**
 * @brief Checks if a city is already in the hash table and updates its pointer.
 *
 * If the city is present in the hash table, the pointer is updated to the stored reference.
 * Otherwise, the city is inserted into the hash table.
 *
 * @param table Pointer to the hash table.
 * @param city_ptr Pointer to the city string. The function may modify this pointer.
 */
void checkPresence(HashTable* table, char** city_ptr) {
    char* city = *city_ptr;
    if (hash_table_contains_key(table, (const void*)city)) {
        *city_ptr = hash_table_get(table, (const void*)city);
        free(city); 
    } else {
        hash_table_put(table, (const void*)city, (const void*)city);
    }
}
/**
 * @brief Reads a CSV file and populates the graph with cities and connections.
 *
 * The graph being used is non-directed.
 * @param gr Pointer to the graph.
 * @param f_in Pointer to the input CSV file.
 */
void populateGraph(Graph gr, FILE* f_in){
    char line[MAX_LENGHT];
    char city1_r[MAX_LENGHT];
    char city2_r[MAX_LENGHT];
    double distance_r;
    HashTable* table = hash_table_create(compare,hash);
    if(!table){
        fprintf(stderr,"Malloc error\n");
        graph_free(gr);
        exit(1);
    }
    while(fgets(line, MAX_LENGHT, f_in)){
        if(sscanf(line, "%[^,],%[^,],%lf", city1_r, city2_r, &distance_r) == 3){
            char* city1 = malloc(strlen(city1_r)+1);
            char* city2 = malloc(strlen(city2_r)+1);
            double* distance = malloc(sizeof(double));
            if(!city1 || !city2 || !distance){
                fprintf(stderr, "Malloc error\n");
                graph_free(gr);
                exit(1);
            }
            strncpy(city1, city1_r, strlen(city1_r)+1);
            strncpy(city2, city2_r, strlen(city2_r)+1);
            checkPresence(table, &city1);
            checkPresence(table, &city2);
            *distance = distance_r;
            if(!graph_contains_node(gr, (const void*)city1))
                graph_add_node(gr, (const void*)city1);
            if(!graph_contains_node(gr, (const void*)city2))
                graph_add_node(gr, (const void*)city2);
            if(graph_add_edge(gr, (const void*)city1, (const void*)city2, (const void*)distance) == 0)
                free(distance);
        }else{
            fprintf(stderr, "Wrong file format\n");
            graph_free(gr);
            hash_table_free(table);
            exit(1);
        }
    }
    hash_table_free(table);
}
/**
 * @brief Performs a breadth-first traversal of the graph from a given starting node.
 *
 *
 * @note the order of the nodes in the adjacency list is determined by the hash function.
 *
 * @param gr Pointer to the graph.
 * @param start Pointer to the starting node.
 * @param compare Function to compare nodes.
 * @param hash Function to compute node hashes.
 * @return Array of visited nodes, terminated by NULL.
 */
void** breadth_first_visit(Graph gr, void* start, int (*compare)(const void*, const void*), unsigned long (*hash)(const void*)){
    void** ret = NULL;
    if(graph_contains_node(gr, (const void*) start)){
        int size = (graph_num_nodes(gr)/2)+1;
        ret = malloc(sizeof(void*)*size);
        int node_in = 0;
        if(ret){
            HashTable* table = hash_table_create(compare, hash);
            Queue q = createQueue();
            void* node;
            void** neighbors;
            if(table && q){
                enqueue(q, start);
                while(!empty(q)){
                    node = dequeue(q);
                    if(!hash_table_contains_key(table, node)){
                        ret[node_in] = node;
                        node_in++;
                        if(node_in == size-1){
                            ret = realloc(ret, size*2 *sizeof(void*));
                            size*=2;
                        }
                        neighbors = graph_get_neighbours(gr, (const void*)node);
                        for(int i = 0; i<graph_num_neighbours(gr, (const void*)node); i++){
                            enqueue(q,neighbors[i]);
                        }
                        if(neighbors)
                            free(neighbors);
                        hash_table_put(table, node, NULL);
                    }
                }
                freeQueue(q);
                hash_table_free(table);
            }else{
                fprintf(stderr,"Malloc error\n");
                free(ret);
                exit(1);
            }
        }else
            fprintf(stderr,"Malloc error\n");
            
        if(node_in < size){
            ret = realloc(ret, (node_in+1)*sizeof(void*));
            ret[node_in] = NULL; 
        }
    }
    
    return ret;
}

/**
 * @brief Writes the results of the breadth-first traversal to an output file.
 *
 * @param breadth_visit Array of visited nodes.
 * @param f_out Pointer to the output file.
 */
void dump_visit(void** breadth_visit, FILE* f_out){
    
    int i = 0;
    while (breadth_visit[i]) {
        fprintf(f_out, "%s\n", (char*)breadth_visit[i]);
        i++;
    }
}
