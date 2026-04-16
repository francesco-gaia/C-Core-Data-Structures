/**
 *@file Array_sort.h
 *
 *@brief This file contains the prototypes for merge_sort() and quick_sort().
 *
 *This header is used to sort generic data.
 *
 *@author
 *Davide Giaccherini, Francesco Gaia
 *@see Array_sort.c
 */
#ifndef Array_sort_h
#define Array_sort_h
#include <stddef.h> 
/**
 *@brief Sorts an array of generic elements using the Merge Sort algorithm.
 *
 *The `merge_sort()` function sorts the elements of a generic array in non-decreasing order.
 *
 *@param base Pointer to the first element of the array.
 *@param nitems Number of elements in the array.
 *@param size Size of each element in the array (in bytes).
 *@param compar Pointer to a comparison function. The comparison function should return:
 *       - A value < 0 if the first element is less than the second.
 *       - 0 if the elements are equal.
 *       - A value > 0 if the first element is greater than the second.
 */
void merge_sort(void *base, size_t nitems, size_t size, int (*compar)(const void*, const void*));
/**
 *@brief Sorts an array of generic elements using the Quick Sort algorithm.
 *
 *The `quick_sort()` function sorts the elements of a generic array in non-decreasing order.
 *
 *@param base Pointer to the first element of the array.
 *@param nitems Number of elements in the array.
 *@param size Size of each element in the array (in bytes).
 *@param compar Pointer to a comparison function. The comparison function should return:
 *       - A value < 0 if the first element is less than the second.
 *       - 0 if the elements are equal.
 *       - A value > 0 if the first element is greater than the second.
 */
void quick_sort(void *base, size_t nitems, size_t size, int (*compar)(const void*, const void*));
#endif
