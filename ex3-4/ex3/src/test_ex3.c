/**
 *@file test_ex3.c
 *
 *@brief  This file serves as an automated test to verify if the library `hash_table.h` works as intended.
 *
 *This file includes:
 *- Test functions for `hash_table_create()`.
 *- Test functions for `hash_table_put()`.
 *- Test functions for `hash_table_get()` (for both existing and non-existing elements).
 *- Test functions for `hash_table_keyset()`.
 *- Test functions for `hash_table_remove()`.
 *- Test functions for `hash_table_contains_key()`.
 *
 *@author
 *Davide Giaccherini, Francesco Gaia
 *
 *@note To compile the program, use `make All` or `make makeTest` in the `ex3/` directory.
 *
 *@see hash_table.h, hash_table.c
 */

#include <assert.h>
#include <string.h>
#include "../include/hash_table.h"

unsigned long simple_hash(const void* key);
int simple_cmp(const void* a, const void* b);
void create_table(HashTable** table);
void insert_elem(HashTable** table, const char* key, const int* a);
void get_elem(HashTable* table, const char* key, const int value);
void get_no_elem(HashTable* table, const char* key);
void get_keyset(HashTable* table, const char* key, const char* key1);
void rm_elem(HashTable** table, const char* key);
void search_key(HashTable* table, const char* key, int result);


/**
 *@brief global variable used to keep trace of the numbero of elements in the hash table
 *
 *The variable is used in the test functions to check if number of elements in a hash table is correct
 */
int count = 0;
/**
 *@brief Main test suite
 *
 *The main function calls the test functions.
 */

int main() {
    HashTable* table;
    const char* key = "abc";
    const char* key2 = "bca";
    const char* wkey = "1";
    const int a = 2;
    const int b = 3;
    
    create_table(&table);
    insert_elem(&table, key, &a);
    insert_elem(&table, key2, &b);
    get_elem(table, key, a); 
    get_elem(table, key2, b); 
    get_no_elem(table, wkey); 
    get_keyset(table, key, key2);
    rm_elem(&table, key);
    get_no_elem(table, key);
    search_key(table, key2, 1);
    search_key(table, key, 0);
    
    return 0;
}
/**
 *@brief Computes a hash value
 *
 *This function returns a hash value for a given key.
 *
 *@param key pointer to a given key
 *@return the hash value
 *
 */

unsigned long simple_hash(const void* key) {
    const char* str = (const char*)key;
    unsigned long hash = 0;
    while (*str) {
        hash = hash * 31 + *str++;
    }
    return hash;
}
/**
 *@brief Compares two pointers
 *
 *This is a simple function to compare two strings.
 *@param a pointer to first element to be compared
 *@param b pointer to second element to be compared
 *@return 1 if the elements are equals, 0 otherwise
 *
 *@warning this functions casts the elements to const char
 */

int simple_cmp(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b) == 0;
}
/**
 *@brief Tests the `hash_table_create()` function
 *
 *This function verifies that the hash table is created correctly. The parameter `table` is initially empty or void.
 *
 *@param table pointer to the hash table; initially empty or void
 *
 *@throws assert() halts the test suite if the table is not created successfully.
 */

void create_table(HashTable** table) {
    *table = hash_table_create(simple_cmp, simple_hash);
    assert(*table != NULL);
}
/**
 *@brief Tests the `hash_table_put()` function
 *
 *This function checks if an element is correctly added to the hash table.
 *
 *@param table pointer to hash table
 *@param key pointer to key element
 *@param a pointer to element value
 *
 *@throws assert() halts the test suite if the element is not inserted successfully.
 */

void insert_elem(HashTable** table, const char* key, const int* a) {
    hash_table_put(*table, (void*)key, (void*)a);
    count++;
    assert(hash_table_size(*table) == count);
}
/**
 *@brief Tests the `hash_table_get()` function
 *
 *This function verifies that elements can be correctly retrieved from the hash table.
 *
 *@param table pointer to hash table
 *@param key pointer to key element
 *@param value pointer to element value
 *
 *@throws assert() halts the test suite if the retrieved element is incorrect or `NULL`.
 */

void get_elem(HashTable* table, const char* key, const int value) {
    int* ret = (int*)hash_table_get(table, (void*)key);
    assert(ret != NULL && *ret == value);
}
/**
 *@brief Tests the `hash_table_get()` function for non-existing elements
 *
 *This function verifies the behavior when trying to retrieve a non-existent element.
 *
 *@param table pointer to table
 *@param key pointer to key element
 *
 *@throws assert() halts the test suite if the result is not `NULL`.
 */

void get_no_elem(HashTable* table, const char* key) {
    int* ret = (int*)hash_table_get(table, (void*)key);
    assert(ret == NULL);
}
/**
 *@brief Tests the `hash_table_keyset()` function
 *
 *This function checks if the returned keyset of the hash table is correct.
 *
 *@param table pointer to hash table
 *@param key pointer to key element
 *@param key1 pointer to second kkey element
 *
 *@throws assert() halts the test suite if the keyset is incorrect.
 */

void get_keyset(HashTable* table, const char* key, const char* key1) {
    void** arr = hash_table_keyset(table);
    assert(arr != NULL && *arr != NULL);
    assert(strcmp((const char*)arr[1], key) == 0);
    assert(strcmp((const char*)arr[0], key1) == 0);
}
/**
 *@brief Tests the `hash_table_remove()` function
 *
 *This function verifies that an element is correctly removed from the hash table.
 *
 *@param table pointer to hash table
 *@param key pointer to key element
 */

void rm_elem(HashTable** table, const char* key) {
    hash_table_remove(*table, (const void*)key);
    count--;
    get_no_elem(*table, key);
}
/**
 *@brief Tests the `hash_table_contains_key()` function
 *
 *This function checks if the hash table correctly identifies whether a key is present.
 *
 *@param table pointer to hash table
 *@param key pointer to key element
 *@param result the result of the correct operation
 *
 *@throws assert() halts the test suite if the result is incorrect.
 */

void search_key(HashTable* table, const char* key, int result) {
    assert(hash_table_contains_key(table, (const void*)key) == result);
}

