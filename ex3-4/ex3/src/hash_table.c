/**
 * @file hash_table.c
 *
 * @brief Implementation of a hash table with dynamic resizing and separate chaining.
 *
 * This file implements a hash table using separate chaining to resolve hash collisions.
 * The hash table dynamically resizes when the number of elements exceeds certain load factors:
 * doubling the table size when the load factor exceeds 0.75, and halving the table size when it drops
 * below 0.25. Operations like insertion, removal, searching, and retrieval of keys are provided.
 *
 * The hash table allows the use of custom comparison and hash functions, enabling support for
 * arbitrary key types.
 *
 * Functions:
 * - hash_table_create: Initializes a new hash table.
 * - hash_table_put: Inserts or updates a key-value pair.
 * - hash_table_get: Retrieves the value associated with a given key.
 * - hash_table_contains_key: Checks if a key is present in the hash table.
 * - hash_table_remove: Removes a key-value pair.
 * - hash_table_size: Returns the number of key-value pairs.
 * - hash_table_keyset: Returns an array of all keys in the hash table.
 * - hash_table_free: Frees all allocated memory associated with the hash table.
 *
 * @see hash_table.h
 *
 * @authors
 * Davide Giaccherini, Francesco Gaia
 */
#include <stdlib.h>
#include <stdbool.h>  
#include "../include/hash_table.h"
/**
 * @struct HashNode
 * @brief A node in the hash table's linked list (bucket).
 *
 * Each node stores a key-value pair and a pointer to the next node in the list, allowing
 * separate chaining for collision resolution.
 */
typedef struct HashNode {
    void* key;              /**< The key stored in the node. */
    void* value;            /**< The value associated with the key. */
    struct HashNode* next;  /**< Pointer to the next node in the same bucket */
} HashNode;
/**
 * @struct HashTable
 * @brief A hash table structure.
 *
 * The hash table uses an array of buckets, where each bucket is a linked list of nodes (HashNode).
 * The table supports custom hash and comparison functions for keys and dynamically resizes as needed.
 */
struct Table {
    HashNode** buckets;       /**< Array of pointers to the hash table's buckets (linked lists). */
    int size;                 /**< The number of buckets in the table. */
    int count;                /**< The total number of elements in the table. */
    int (*cmp)(const void*, const void*);  /**< Function to compare keys for equality. */
    unsigned long (*hash)(const void*);    /**< Function to compute the hash value of a key. */
};
/**
 * @brief Creates a new hash table.
 *
 * This function creates and initializes a new hash table, setting up the required memory
 * for the hash table structure and the bucket array. It requires two function pointers:
 * one for comparing keys and one for calculating the hash values of keys.
 *
 * @param cmp A pointer to a function that compares two keys.
 * @param hash A pointer to a function that computes the hash value of a key.
 * @return A pointer to the newly created hash table, or NULL if memory allocation fails.
 */
 
HashTable* hash_table_create(int (*cmp)(const void*, const void*), unsigned long (*hash)(const void*)) {
    HashTable* table = NULL;
    if (cmp && hash){
        table = malloc(sizeof(HashTable));
        if (table){
            int default_size = 100;
            table->buckets = calloc(default_size, sizeof(HashNode*));
            if (!table->buckets) {
                free(table);
                table = NULL;
            }else{
                table->size = default_size;
                for (int i = 0; i < table->size; i++) {
                    table->buckets[i] = NULL;
                }
                table->count = 0;
                table->cmp = cmp;
                table->hash = hash;
            }
        }
    }

    return table;
}
/**
 * @brief Resizes the hash table when the number of elements grows or shrinks.
 *
 * This function reallocates the hash table's bucket array, redistributes the existing nodes
 * into the new buckets, and updates the table size. The table is resized based on a new
 * capacity value passed as an argument.
 *
 * @param table The hash table to be resized.
 * @param new_capacity The new size for the hash table's bucket array.
 */
void resize_table(HashTable* table, int new_capacity) {
    HashNode** new_buckets = calloc(new_capacity, sizeof(HashNode*));
    if (new_buckets) {
        for (int i = 0; i < table->size; i++) { 
            HashNode* current = table->buckets[i];
            while (current) {
                unsigned long hash = table->hash(current->key);
                int new_index = hash % new_capacity;
                HashNode* next = current->next; 
                current->next = new_buckets[new_index];
                new_buckets[new_index] = current;
                current = next; 
            }
        }
        free(table->buckets);
        table->buckets = new_buckets;
        table->size = new_capacity;
    }
}
/**
 * @brief Inserts or updates a key-value pair in the hash table.
 *
 * This function inserts a new key-value pair into the hash table or updates the value
 * of an existing key. If the table reaches a load factor greater than 0.75, it triggers a resize
 * to double the size of the table.
 *
 * @param table The hash table to insert or update the key-value pair.
 * @param key The key associated with the value to be inserted.
 * @param value The value associated with the key.
 */
void hash_table_put(HashTable* table, const void* key, const void* value) {
    bool key_found = false;
    if (table && key){ 
        unsigned long hash = table->hash(key);
        int index = hash % table->size;
        HashNode* current = table->buckets[index];
        HashNode* prev = NULL;
        while (current) {
            if (table->cmp(current->key, key) == 1) {
                current->value = (void*)value;
                key_found = true;
                break;
            }
            prev = current;
            current = current->next;
        }
        if(!key_found){
            HashNode* new_node = malloc(sizeof(HashNode));
            if (new_node){ 
                new_node->key = (void*)key;
                new_node->value = (void*)value;
                new_node->next = NULL;
                if (prev) {
                    prev->next = new_node;
                } else {
                    table->buckets[index] = new_node;
                }
                table->count+=1;
            }
            if(0.75 * table->size < table->count){
                resize_table(table, table->size*2);
            }
        }
    }
}
/**
 * @brief Retrieves the value associated with a given key.
 *
 * This function searches for the specified key in the hash table and returns the associated value
 * if the key is found. If the key is not found, it returns NULL.
 *
 * @param table The hash table to search in.
 * @param key The key to search for.
 * @return The value associated with the key, or NULL if the key is not found.
 */
void* hash_table_get(const HashTable* table, const void* key) {
    void* ret = NULL;
    if (table && key){
        unsigned long hash = table->hash(key);
        int index = hash % table->size;
        HashNode* current = table->buckets[index];
        while (current) {
            if (table->cmp(current->key, key) == 1) {
                ret = (void*)current->value; 
                break;
            }
            current = current->next;
        }
    }
    return ret;
}
/**
 * @brief Checks if a key is present in the hash table.
 *
 * This function checks if the given key exists in the hash table by searching through the
 * corresponding bucket and comparing keys using the provided comparison function.
 *
 * @param table The hash table to search in.
 * @param key The key to check for.
 * @return 1 if the key is found, 0 otherwise.
 */
int hash_table_contains_key(const HashTable* table, const void* key) {
    int found = 0; 

    if (table && key) {
        unsigned long hash = table->hash(key);
        int index = hash % table->size;
        HashNode* current = table->buckets[index];
        while (current) {
            if (table->cmp(current->key, key) == 1) {
                found = 1; 
                break;
            }
            current = current->next;
        }
    }

    return found; 
}
/**
 * @brief Removes a key-value pair from the hash table.
 *
 * This function searches for a key in the hash table, and if found, removes the associated
 * key-value pair by updating the bucket and freeing the memory used by the node.
 * If the table's load factor drops below 0.25, it triggers a resize to halve the size of the table.
 *
 * @param table The hash table from which the key-value pair should be removed.
 * @param key The key of the pair to remove.
 */
void hash_table_remove(HashTable* table, const void* key) {
    if (table && key){
        unsigned long hash = table->hash(key);
        int index = hash % table->size;
        HashNode* current = table->buckets[index];
        HashNode* prev = NULL;
        while (current) {
            if (table->cmp(current->key, key) == 1) {
                if (prev) {
                    prev->next = current->next;
                } else {
                    table->buckets[index] = current->next;
                }
                free(current);
                table->count-=1;
                if(0.25 * table->size > table->count)
                    resize_table(table, table->size/2);
                break;
            }
            
            prev = current;
            current = current->next;
        }
    }
}
/**
 * @brief Returns the number of key-value pairs in the hash table.
 *
 * This function returns the current number of elements stored in the hash table.
 *
 * @param table The hash table to query.
 * @return The number of elements in the hash table.
 */
int hash_table_size(const HashTable* table) {
    int ret = 0;
    
    if(table)
        ret = table->count;
    
    return ret;
}
/**
 * @brief Retrieves an array of all keys in the hash table.
 *
 * This function allocates an array and populates it with all the keys stored in the hash table.
 * It returns a pointer to the array of keys.
 *
 * @param table The hash table to query.
 * @return An array containing all keys in the hash table.
 */
void** hash_table_keyset(const HashTable* table) {
    void** keyset = NULL;
    
    if (table && table->count > 0){
         keyset = malloc(table->count * sizeof(void*));
        if (keyset){
            int index = 0; 
            for (int i = 0; i < table->size; i++) {
                HashNode* current = table->buckets[i];
                while (current) {
                    keyset[index++] = (void*)current->key; 
                    current = current->next;
                }
            }
        }
    }

    return keyset;
}
/**
 * @brief Frees all memory associated with the hash table.
 *
 * This function frees all nodes in the hash table and the memory used for the bucket array.
 * It also frees the memory for the hash table structure itself.
 *
 * @param table The hash table to free.
 */
void hash_table_free(HashTable* table) {
    if (table){ 
        for (int i = 0; i < table->size; i++) {
            HashNode* current = table->buckets[i];
            while (current) {
                HashNode* temp = current;
                current = current->next;
                free(temp); 
            }
        }        
        free(table->buckets);        
        free(table);
    }
}
