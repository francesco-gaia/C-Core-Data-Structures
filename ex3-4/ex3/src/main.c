/**
 * @file main.c
 *
 * @brief This program analyzes a text file and identifies the most frequent word.
 *
 * The program reads a text file, processes its content by removing punctuation,
 * handling special characters (like em dashes), and splitting words based on certain delimiters.
 * It then calculates the frequency of each word using a hash table and determines the most frequent one.
 *
 * Features:
 * - Customizable minimum word length.
 * - Replacement of em dashes with standard hyphens.
 * - Case-insensitive word comparison.
 * - Tokenization of words based on hyphen delimiters.
 *
 * Usage:
 * ```
 * main <file> <minimum_length>
 * ```
 *
 * Example:
 * ```
 * main text.txt 5
 * ```
 *
 * @note The program uses a hash table implementation provided by `hash_table.h`.
 * @note Em dashes are treated as hyphens for splitting words.
 *
 * @see hash_table.h, hash_table.c
 * @authors
 * Davide Giaccherini, Francesco Gaia
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include "../include/hash_table.h"

#define MAX_WORD_LEN 256

int string_equals(const void* a, const void* b);
unsigned long string_hash(const void* key);
void clean_word(char* word);
void replace_em_dash_with_hyphen(char* str);
void add_word_to_table(char* word, int min_length, HashTable* table);
void process_file(const char* filename, int min_length, HashTable* table);
void find_most_frequent(HashTable* table, char** frequent_word, int* max_count);

/**
 * @brief Main function of the program.
 *
 * This function manages the entire flow of the program:
 * 1. Checks if the correct parameters are passed.
 * 2. Creates a hash table to store the word frequencies.
 * 3. Processes the input file, cleaning and adding words to the table.
 * 4. Finds the most frequent word in the table.
 * 5. Prints the most frequent word and its count.
 * 6. Frees the hash table memory and exits the program.
 *
 * @param argc The number of arguments passed to the program.
 * @param argv Array of strings containing the arguments passed.
 * @return EXIT_SUCCESS if the program completes successfully, otherwise exits with an error code.
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <file> <lunghezza_minima>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char* filename = argv[1];
    int min_length = atoi(argv[2]);
    if (min_length <= 0) {
        fprintf(stderr, "Errore: la lunghezza minima deve essere positiva.\n");
        exit(EXIT_FAILURE);
    }
    HashTable* table = hash_table_create(string_equals, string_hash);
    if (table == NULL) {
        fprintf(stderr, "Errore: creazione tabella hash fallita.\n");
        exit(EXIT_FAILURE);
    }

    process_file(filename, min_length, table);

    char* frequent_word = NULL;
    int max_count = 0;
    find_most_frequent(table, &frequent_word, &max_count);

    if (frequent_word != NULL) {
        printf("Parola piu' frequente: '%s' con %d occorrenze\n", frequent_word, max_count);
    } else {
        printf("Nessuna parola soddisfa il criterio.\n");
    }

    hash_table_free(table);
    return EXIT_SUCCESS;
}
/**
 * @brief Compares two strings for equality.
 *
 * This function is used as the equality comparator in the hash table.
 *
 * @param a Pointer to the first string.
 * @param b Pointer to the second string.
 * @return 1 if the strings are equal, 0 otherwise.
 */
int string_equals(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b) == 0;
}
/**
 * @brief Calculates a deterministic hash value for a string.
 *
 * This function computes a hash value using the djb2 algorithm
 * and is used as the hash function in the hash table.
 *
 * @param key Pointer to the string.
 * @return Hash value of the string.
 */
unsigned long string_hash(const void* key) {
    const char* str = (const char*)key;
    unsigned long hash = 0;
    while (*str) {
        hash = (hash * 31) + (unsigned char)(*str++);
    }
    return hash;
}
/**
 * @brief Cleans a word by removing punctuation and converting to lowercase.
 *
 * This function retains only alphanumeric characters in the word
 * and converts all letters to lowercase.
 *
 * @param word Pointer to the word to be cleaned.
 */
void clean_word(char* word) {
    int i = 0, j = 0;
    while (word[i]) {
        if (isalnum((unsigned char)word[i])) { 
            word[j++] = tolower((unsigned char)word[i]); 
        }
        i++;
    }
    word[j] = '\0';
}
/**
 * @brief Replaces all occurrences of em dashes with standard hyphens in a string.
 *
 * This function scans the string for em dashes (UTF-8 encoding: 0xE28094)
 * and replaces them with a single hyphen '-'.
 *
 * @param str Pointer to the string to process.
 */
void replace_em_dash_with_hyphen(char* str) {
    while (*str) {
        if ((unsigned char)*str == 0xE2 && (unsigned char)*(str + 1) == 0x80 && (unsigned char)*(str + 2) == 0x94) {
            *str = '-';            
            memmove(str + 1, str + 3, strlen(str + 3) + 1); 
        } else {
            str++;
        }
    }
}
/**
 * @brief Adds a word to the hash table, updating its frequency count.
 *
 * If the word is already in the table, its count is incremented.
 * Otherwise, it is added with an initial count of 1.
 *
 * @param word Pointer to the word to add.
 * @param min_length Minimum length of the word to consider.
 * @param table Pointer to the hash table.
 */
void add_word_to_table(char* word, int min_length, HashTable* table) {
    if (strlen(word) >= min_length) {
        int* count = (int*)hash_table_get(table, (const void*)word);
        if (count != NULL) {
            (*count)++;
        } else {
            int* new_count = malloc(sizeof(int));
            if (new_count == NULL) {
                perror("Errore allocazione memoria");
                exit(EXIT_FAILURE);
            }
            *new_count = 1;
            char* key = malloc(strlen(word) + 1); 
            if (key == NULL) {
                perror("Errore allocazione memoria");
                exit(EXIT_FAILURE);
            }
            strcpy(key, word); 

            hash_table_put(table, (void*)key, (void*)new_count); 
        }
    }
}
/**
 * @brief Processes the text file and populates the hash table with word frequencies.
 *
 * This function reads words from the file, cleans them, and adds them to the hash table.
 * Words are split by hyphens and em dashes, and only those meeting the minimum length are considered.
 *
 * @param filename Name of the file to process.
 * @param min_length Minimum length of words to consider.
 * @param table Pointer to the hash table.
 */
void process_file(const char* filename, int min_length, HashTable* table) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Errore apertura file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LEN];
    while (fscanf(file, "%255s", word) == 1) {
        replace_em_dash_with_hyphen(word); 
        char* token = strtok(word, "-");  
        while (token != NULL) {
            clean_word(token); 
            add_word_to_table(token, min_length, table);
            token = strtok(NULL, "-");
        }
    }
    fclose(file);
}
/**
 * @brief Finds the most frequent word in the hash table.
 *
 * This function iterates through the hash table to determine the word
 * with the highest frequency.
 *
 * @param table Pointer to the hash table.
 * @param frequent_word Pointer to store the most frequent word.
 * @param max_count Pointer to store the frequency of the most frequent word.
 */
void find_most_frequent(HashTable* table, char** frequent_word, int* max_count) {
    *frequent_word = NULL;
    *max_count = 0;

    void** keys = hash_table_keyset(table); 
    int num_keys = hash_table_size(table);

    for (int i = 0; i < num_keys; i++) {
        int* count = (int*)hash_table_get(table, keys[i]);
        if (*count > *max_count) {
            *max_count = *count;
            *frequent_word = (char*)keys[i];
        }
    }

    free(keys); 
}
