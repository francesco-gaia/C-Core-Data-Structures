/**
 * @file hash_table.h
 *
 * @brief Header file for a hash table implementation.
 *
 * This file defines the structures and functions necessary to create and manage a hash table
 * with separate chaining for collision resolution. It supports basic operations such as insertion,
 * retrieval, removal, and resizing, and allows custom hash and comparison functions for the keys.
 *
 * @see hash_table.c
 *
 * @authors
 * Davide Giaccherini, Francesco Gaia
 */
#ifndef hash_table_h
#define hash_table_h

typedef struct Table HashTable;
/**
 * @brief Creates a new hash table.
 *
 * Initializes a hash table with given comparison and hash functions.
 *
 * @param cmp A function to compare keys.
 * @param hash A function to compute the hash value of keys.
 * @return A pointer to the new hash table, or NULL if memory allocation fails.
 */
HashTable* hash_table_create(int (*cmp)(const void*, const void*), unsigned long (*hash)(const void*));

/**
 * @brief Resizes the hash table.
 *
 * Resizes the table when the load factor exceeds certain thresholds (doubling or halving).
 *
 * @param table The hash table to resize.
 * @param new_capacity The new size for the table.
 */
void resize_table(HashTable* table, int new_capacity);

/**
 * @brief Inserts or updates a key-value pair.
 *
 * Adds a new key-value pair or updates an existing one in the hash table.
 *
 * @param table The hash table to modify.
 * @param key The key to insert or update.
 * @param value The value associated with the key.
 */
void hash_table_put(HashTable* table, const void* key, const void* value);

/**
 * @brief Retrieves the value for a given key.
 *
 * Searches the table for the key and returns the associated value.
 *
 * @param table The hash table to search.
 * @param key The key to find.
 * @return The value associated with the key, or NULL if not found.
 */
void* hash_table_get(const HashTable*, const void*);

/**
 * @brief Checks if a key exists in the hash table.
 *
 * Verifies whether a key is present in the table.
 *
 * @param table The hash table to search.
 * @param key The key to check for.
 * @return 1 if the key exists, 0 otherwise.
 */
int hash_table_contains_key(const HashTable*, const void*);

/**
 * @brief Removes a key-value pair.
 *
 * Removes a key-value pair from the table.
 *
 * @param table The hash table to modify.
 * @param key The key to remove.
 */
void hash_table_remove(HashTable*, const void*);

/**
 * @brief Gets the number of key-value pairs.
 *
 * Returns the current number of elements in the hash table.
 *
 * @param table The hash table to query.
 * @return The number of elements in the table.
 */
int hash_table_size(const HashTable*);

/**
 * @brief Retrieves all keys in the hash table.
 *
 * Returns an array of all keys stored in the table.
 *
 * @param table The hash table to query.
 * @return An array of keys in the table.
 */
void** hash_table_keyset(const HashTable*);

/**
 * @brief Frees the hash table's memory.
 *
 * Frees all memory associated with the hash table.
 *
 * @param table The hash table to free.
 */
void hash_table_free(HashTable*);
#endif /* hash_table_h */
