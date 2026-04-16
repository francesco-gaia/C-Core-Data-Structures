/**
 *@file graph.c
 *
 *@brief Implementation of a sparse graph using hash tables.
 *
 *This file contains the implementations of the functions used to create and interact with a sparse graph.
 *This implementation is optimized for sparse graphs, providing optimal time complexities. Using this file for non-sparse graphs may result in higher time complexities.
 *The graph can be filled with generic data `(void*)`, both for nodes and labels.
 *
 *The available functions are:
 * - graph_create
 * - graph_is_directed
 * - graph_is_labelled
 * - graph_add_node
 * - graph_add_edge
 * - graph_contains_node
 * - graph_contains_edge
 * - graph_remove_node
 * - graph_remove_edge
 * - graph_num_nodes
 * - graph_num_edges
 * - graph_get_nodes
 * - graph_get_edges
 * - graph_get_neighbours
 * - graph_num_neighbours
 * - graph_get_label
 * - graph_free
 *
 *For more information about the functions, see below or check hash_table_graph.h.
 *
 *@see graph.h
 *
 *@authors
 *Davide Giaccherini, Francesco Gaia
 */
#include <stdio.h>
#include <stdlib.h>
#include "../include/graph.h"
/**
 *@struct graph
 *@brief Structure used to manage the graph.
 *
 *@note This struct should not be used directly.
 *@note To interact with this struct, use the functions implemented in this file.
 */
struct graph {
    int labelled; ///< Indicates if the graph is labelled (1) or not labelled (0).
    int directed; ///< Indicates if the graph is directed (1) or undirected (0).
    int n_edges; ///< The number of edges present in the graph.
    HashTable* nodes; ///< Hash table containing the nodes of the graph. The hash table consists of key = node; value = adjacency list. The adjacency list is implemented using a hash table.
    int (*compare)(const void*, const void*); ///< Function used to compare nodes. It must return 1 if the nodes are equal, 0 otherwise.
    unsigned long (*hash)(const void*); ///< Hashing function.
};
/**
 *@brief Creates a new graph.
 *
 *The function allocates memory for the graph and for the hash table containing the nodes.
 *It also initializes all other data of the graph.
 *
 *@param labelled Indicates if the graph is labelled (1) or unlabelled (0).
 *@param directed Indicates if the graph is directed (1) or undirected (0).
 *@param compare Pointer to a function that compares two nodes. It must return 1 if the nodes are equal, 0 otherwise.
 *@param hash Pointer to a hashing function.
 *@return Pointer to the new graph, or NULL if parameters are incorrect or memory allocation fails.
 */
Graph graph_create(int labelled, int directed, int (*compare)(const void*, const void*), unsigned long (*hash)(const void*)){
    Graph newGraph = (Graph)malloc(sizeof(struct graph));
    if(newGraph && labelled >= 0 && labelled <= 1 && directed >=0 && directed <= 1){
        newGraph->nodes = hash_table_create(compare, hash);
        if(newGraph->nodes){
            newGraph->labelled = labelled;
            newGraph->directed = directed;
            newGraph->compare = compare;
            newGraph->hash = hash;
            newGraph->n_edges = 0;
        }else{
            free(newGraph);
            newGraph = NULL;
        }
    }
    return newGraph;
}
/**
 *@brief Checks if the graph is directed.
 *
 *@param gr Pointer to an existing graph.
 *@return -1 if gr is NULL, 0 if the graph is undirected, 1 if the graph is directed.
 */
int graph_is_directed(const Graph gr){
    
    int ret = -1;
    if(gr)
        ret = gr->directed;
    return ret;
}
/**
 *@brief Checks if the graph is labelled.
 *
 *@param gr Pointer to an existing graph.
 *@return -1 if gr is NULL, 0 if the graph is unlabelled, 1 if the graph is labelled.
 */
int graph_is_labelled(const Graph gr){
    
    int ret = -1;
    if(gr)
        ret = gr->labelled;
    return ret;
}
/**
 *@brief Inserts a new node in the graph.
 *
 *This function checks if the parameters are valid, allocates memory for the adjacency list of the node, and inserts the node into the graph.
 *
 *@param gr Pointer to an existing graph.
 *@param node Pointer to the node to be inserted.
 *@return 0 if insertion fails, 1 if insertion succeeds.
 */
int graph_add_node(Graph gr, const void* node){
    
    int ret = 0;
    if(gr && node){
        if(gr->nodes){
            if(!hash_table_contains_key(gr->nodes, node)){
                HashTable* ad_list = hash_table_create(gr->compare, gr->hash);
                if(ad_list){
                    hash_table_put(gr->nodes, node, (void*)ad_list);
                    ret = hash_table_contains_key(gr->nodes, node);
                }
            }
        }
    }
    return ret;
}
/**
 *@brief Adds a new edge to the graph.
 *
 *The function checks if the parameters are valid and if the two given nodes are in the graph.
 *It then inserts `node2` inside the adjacency list of `node1`, along with the `label`.
 *If the graph is undirected, it inserts `node1` into the adjacency list of `node2`.
 *
 *@param gr Pointer to an existing graph.
 *@param node1 Pointer to the first node, representing the start of the edge.
 *@param node2 Pointer to the second node, representing the destination of the edge.
 *@param label The label of the edge. If the graph is not labelled, this parameter is ignored.
 *@return 0 if insertion fails, 1 if insertion is successful.
 */
int graph_add_edge(Graph gr, const void* node1, const void* node2, const void* label){
    int ret = 0;
    if(gr){
        if(node1 && node2 && gr->nodes){
            if((gr->labelled && label)||(!gr->labelled)){
                if(hash_table_contains_key(gr->nodes, node1) && hash_table_contains_key(gr->nodes, node2)){
                    HashTable* ad_list = hash_table_get(gr->nodes, node1);
                    if(ad_list){
                        if(!hash_table_contains_key(ad_list, node2)){
                            hash_table_put(ad_list, node2, label);
                            ret = 1;
                            gr->n_edges++;
                            if(!gr->directed){
                                ad_list = hash_table_get(gr->nodes, node2);
                                if(ad_list)
                                    hash_table_put(ad_list, node1, label);
                                else
                                    ret = 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
/**
 *@brief Checks if a node is in the graph.
 *
 *Checks if a node is in the hash table containing the nodes.
 *
 *@param gr Pointer to an existing graph.
 *@param node Pointer to the node to be searched.
 *@return 0 if the node is not present, 1 if the node is present.
 */
int graph_contains_node(const Graph gr, const void* node){
    
    int ret = 0;
    if(gr && node){
        if(gr->nodes){
            ret = hash_table_contains_key(gr->nodes, node);
        }
    }
    return ret;
}
/**
 *@brief Checks if an edge is present in the graph.
 *
 *The function checks if `node2` is in the adjacency list of `node1`.
 *
 *@param gr Pointer to an existing graph.
 *@param node1 Pointer to the first node, representing the start of the edge.
 *@param node2 Pointer to the second node, representing the destination of the edge.
 *@return 0 if the edge is not present, 1 if the edge is present.
 */
int graph_contains_edge(const Graph gr, const void* node1, const void* node2){
    
    int ret = 0;
    if(gr && node1 && node2){
        if(gr->nodes){
            if(hash_table_contains_key(gr->nodes, node1) && hash_table_contains_key(gr->nodes, node2)){
                HashTable* ad_list = hash_table_get(gr->nodes, node1);
                if(ad_list)
                    ret = hash_table_contains_key(ad_list, node2);
            }
        }
    }
    return ret;
}
/**
 *@brief Removes a node from the graph.
 *
 *This function checks if the node is in the graph. If so:
 * - If the graph is directed, it frees the adjacency list of the `node`, removes it from the graph, and removes all the edges that had `node` as a destination.
 * - If the graph is undirected, it removes `node` from all the adjacency lists of its neighbours. Then, it frees the adjacency list of `node` and removes `node` from the graph.
 *
 *@param gr Pointer to the graph.
 *@param node Pointer to the node to be removed.
 *@return 0 if removal fails, 1 otherwise.
 */
int graph_remove_node(Graph gr, const void* node){
    int ret = 0;
    if(gr && node){
        if(gr->nodes){
            if(hash_table_contains_key(gr->nodes, node)){
                HashTable* ad_list = hash_table_get(gr->nodes, node);
                if(ad_list){
                    gr->n_edges-=hash_table_size(ad_list);
                    void** nodes;
                    if(gr->directed){
                        hash_table_free(ad_list);
                        hash_table_remove(gr->nodes, node);
                        nodes = hash_table_keyset(gr->nodes);
                        for(int i = 0; i<hash_table_size(gr->nodes); i++){
                            ad_list = hash_table_get(gr->nodes, nodes[i]);
                            if(hash_table_contains_key(ad_list, node)){
                                hash_table_remove(ad_list, node);
                                gr->n_edges--;
                            }
                        }
                        free(nodes);
                        ret = 1;
                    }else{
                        void** ad_nodes = hash_table_keyset(ad_list);
                        HashTable* list;
                        for(int i = 0; i<hash_table_size(ad_list); i++){
                            list = hash_table_get(gr->nodes, ad_nodes[i]);
                            hash_table_remove(list, node);
                        }
                        hash_table_free(ad_list);
                        hash_table_remove(gr->nodes, node);
                        free(ad_nodes);
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}
/**
 *@brief Removes an edge from the graph.
 *
 *After checking if the edge is present, it removes `node2` from the adjacency list of `node1`.
 *If the graph is undirected, it also removes `node1` from the adjacency list of `node2`.
 *
 *@param gr Pointer to the graph.
 *@param node1 Pointer to the starting point of the edge.
 *@param node2 Pointer to the ending point of the edge.
 *@return 0 if removal fails, 1 otherwise.
 */
int graph_remove_edge(Graph gr, const void* node1, const void* node2) {
    int ret = 0;
    if (gr && node1 && node2) {
        if (gr->nodes) {
            if(hash_table_contains_key(gr->nodes, node1) && hash_table_contains_key(gr->nodes, node2)){
                HashTable* ad_list = hash_table_get(gr->nodes, node1);
                if(hash_table_contains_key(ad_list, node2) && ad_list){
                    hash_table_remove(ad_list, node2);
                    gr->n_edges--;
                    if(!gr->directed){
                        ad_list = hash_table_get(gr->nodes, node2);
                        hash_table_remove(ad_list, node1);
                    }
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
/**
 *@brief Returns the number of nodes in the graph.
 *
 *The function returns the size of the hash table `nodes`.
 *
 *@param gr Pointer to the graph.
 *@return The number of nodes.
 */
int graph_num_nodes(const Graph gr){
    
    int ret = 0;
    if(gr){
        if(gr->nodes)
            ret = hash_table_size(gr->nodes);
    }
    return ret;
}
/**
 *@brief Returns the number of edges in the graph.
 *
 *@param gr Pointer to the graph.
 *@return The number of edges.
 */
int graph_num_edges(const Graph gr){
    
    int ret = 0;
    if(gr)
        ret = gr->n_edges;
    return ret;
}
/**
 *@brief Returns the nodes in the graph.
 *
 *If the graph exists, it returns all the keys of the hash table `nodes`. The keys are pointers to the nodes.
 *
 *@param gr Pointer to the graph.
 *@return An array of pointers to nodes, or NULL in case of an error.
 */

void** graph_get_nodes(const Graph gr){
    
    void** ret = NULL;
    if(gr){
        if(gr->nodes){
            ret = hash_table_keyset(gr->nodes);
        }
    }
    return ret;
}
/**
 *@brief Support function used to create an `Edge` struct.
 *
 *The function allocates memory for an `Edge` struct, filling it with the details of the given edge.
 *
 *@param node1 Pointer to the starting node of the edge.
 *@param node2 Pointer to the destination node of the edge.
 *@param label Pointer to the edge label.
 *@param labelled Value used to determine if the graph is labelled or unlabelled.
 *@return A pointer to an `Edge` struct, NULL if memory allocation fails.
 *
 *@note If labelled = 0, then the default label is NULL, and the parameter `label` is ignored.
 */
Edge* createEdge(const void* node1, const void* node2, const void* label, int labelled){
    
    Edge* edge = (Edge*)malloc(sizeof(Edge));
    if(edge){
        edge->source = (void*)node1;
        edge->dest = (void*)node2;
        if(labelled == 1)
            edge->label = (void*)label;
        else
            edge->label = NULL;
    }
    return edge;
}

/**
 *@brief Support function used to free an `Edge` array.
 *
 *This function is only used if the graph is undirected.
 *The function frees the `Edge` structs saved in the `Edge` array.
 *It then frees the `Edge` array.
 *
 *@param removed Array of pointers to `Edge` structs.
 *@param rem_count The size of the array.
 *@param gr Pointer to an existing graph.
 */
void freeRemoved(Edge** removed, int rem_count, Graph gr){
    
    HashTable* ad_list;
    for (int i = 0; i < rem_count; i++) {
        ad_list = hash_table_get(gr->nodes, removed[i]->source);
        hash_table_put(ad_list, removed[i]->dest, removed[i]->label);
        free(removed[i]);
    }
    free(removed);
}
/**
 *@brief Returns all edges of the graph.
 *
 *For an undirected graph, to avoid duplicating edges, the function temporarily stores them in an `Edge` array and removes them from the graph.
 *After populating the return array, the edges are reinserted into the graph and the temporary array is freed.
 *
 *@param gr Pointer to the graph.
 *@return An array of pointers to `Edge` elements, or NULL in case of an error.
 */
Edge** graph_get_edges(const Graph gr) {
    Edge** edges = NULL;
    void** nodes;
    if (gr) {
        if (gr->nodes) {
            edges = (Edge**)malloc(sizeof(Edge*) * gr->n_edges);
            if (edges) {
                nodes = hash_table_keyset(gr->nodes);
                HashTable* ad_list;
                HashTable* ad_l2;
                void** ad_nodes;
                Edge* edge;
                Edge** removed;
                int rem_count = 0;
                int edge_count = 0;
                if (!gr->directed)
                    removed = (Edge**)malloc(sizeof(Edge*) * (gr->n_edges/2)+1);
                for (int i = 0; i < hash_table_size(gr->nodes); i++) {
                    ad_list = hash_table_get(gr->nodes, nodes[i]);
                    ad_nodes = hash_table_keyset(ad_list);
                    for (int j = 0; j < hash_table_size(ad_list); j++) {
                        edge = createEdge(nodes[i], ad_nodes[j], hash_table_get(ad_list, ad_nodes[j]), gr->labelled);
                        edges[edge_count] = edge;
                        edge_count++;
                        if (!gr->directed) {
                            ad_l2 = hash_table_get(gr->nodes, ad_nodes[j]);
                            edge = createEdge(ad_nodes[j], nodes[i], hash_table_get(ad_list, ad_nodes[j]), gr->labelled);
                            removed[rem_count] = edge;
                            rem_count++;
                            hash_table_remove(ad_l2, nodes[i]);
                        }
                    }
                    free(ad_nodes);
                }
                free(nodes);
                if (!gr->directed) {
                    freeRemoved(removed, rem_count, gr);
                }
            }
        }
    }

    return edges;
}
/**
 *@brief Returns the neighbors of a given node.
 *
 *The function returns the adjacency list's keys of the `node`.
 *
 *@param gr Pointer to the graph.
 *@param node Pointer to the node.
 *@return An array of pointers to the neighbors, or NULL in case of an error.
 */
void** graph_get_neighbours(const Graph gr, const void* node){
    
    void** neighbours = NULL;
    int n_index = 0;
    if(gr && node){
        if(gr->nodes && hash_table_contains_key(gr->nodes, node)){
            HashTable* ad_list = hash_table_get(gr->nodes, node);
            if(hash_table_size(ad_list) != 0)
                neighbours = hash_table_keyset(ad_list);
        }
    }
    return neighbours;
}
/**
 *@brief Returns the number of neighbors of a given node.
 *
 *The function returns the adjacency list size of the `node`.
 *
 *@param gr Pointer to the graph.
 *@param node Pointer to the node.
 *@return The number of neighbors.
 */
int graph_num_neighbours(const Graph gr, const void* node){
    int ret = 0;
    if(gr && node){
        if(gr->nodes && hash_table_contains_key(gr->nodes, node)){
            HashTable* ad_list = hash_table_get(gr->nodes, node);
            ret = hash_table_size(ad_list);
        }
    }
    return ret;
}
/**
 *@brief Returns the label of an existing edge.
 *
 *After checking if the edge exists, it returns the label stored in the adjacency list of `node1`.
 *@note If the graph is non-labelled the default return value is null.
 *
 *@param gr Pointer to the graph.
 *@param node1 Pointer to the starting node of the edge.
 *@param node2 Pointer to the destination node of the edge.
 *@return A pointer to the edge label, or NULL in case of an error.
 */
void* graph_get_label(const Graph gr, const void* node1, const void* node2){
    
    void* label = NULL;
    if(gr && node1 && node2){
        if(gr->nodes && hash_table_contains_key(gr->nodes, node1) && hash_table_contains_key(gr->nodes, node2) && gr->labelled){
            HashTable* ad_list = hash_table_get(gr->nodes, node1);
            label = hash_table_get(ad_list, node2);
        }
    }
    return label;
}
/**
 *@brief Frees the graph.
 *
 *The function frees all the memory allocated for the graph.
 *The inserted node and labels are NOT freed, allowing the user to use them again.
 *
 *@param gr Pointer to the graph.
 */
void graph_free(Graph gr){
    
    if(gr){
        if(gr->nodes){
            void** keyset = hash_table_keyset(gr->nodes);
            HashTable* ad_list;
            if(keyset){
                for(int i=0; i<hash_table_size(gr->nodes); i++){
                    ad_list = hash_table_get(gr->nodes, keyset[i]);
                    hash_table_free(ad_list);
                    hash_table_remove(gr->nodes, keyset[i]);
                }
                free(keyset);
            }
            hash_table_free(gr->nodes);
            free(gr);
        }
    }
}
