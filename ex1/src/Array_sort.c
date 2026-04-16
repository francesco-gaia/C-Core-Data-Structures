/**
 * @file Array_sort.c
 * 
 * @brief File containing the implementation of merge_sort() and quick_sort().
 *
 * This file provides the definition of the sorting algorithms merge_sort and
 * quick_sort, used to sort arrays efficiently.
 * Both functions support generic
 * data types by requiring a user-defined comparison function.
 *
 * @author
 * Davide Giaccherini, Francesco Gaia

 * @see Array_sort.h
 */

#include "../include/Array_sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Temporary variable used to swap elements in quick_sort.
 *
 * This global variable is used as a temporary buffer to swap two elements
 * during the quick_sort function. To improve efficiency, it is allocated once
 * and freed after sorting is complete.
 *
 * @see sw()
 */
void *t;

/**
 * @brief Merges two sorted subarrays into a single sorted subarray.
 *
 * This function merges two subarrays defined by the indices [low, pivot] and
 * [pivot+1, high]. It uses temporary arrays to store the subarrays, compares
 * their elements, and writes the merged result back to the original array.
 *
 * @param base Pointer to the first element of the array to the divied in subarrays.
 * @param size Size of each element in the array (in bytes).
 * @param low Starting index of the first subarray.
 * @param pivot Ending index of the first subarray and pivot point.
 * @param high Ending index of the second subarray.
 * @param compar Pointer to a comparison function for the elements.
 *
 * @throws If memory allocation fails prints error message
 *
 * @see merge_sort_recursive()
 */
void merge(void *base, size_t size, size_t low, size_t pivot, size_t high, int (*compar)(const void*, const void*)){
    size_t n1 = pivot-low+1;
    size_t n2 = high-pivot;
    void *L = malloc(size*n1);
    void *R = malloc(size*n2);
    
    if (L==NULL || R==NULL) {
        perror("malloc failed");
        if(L!=NULL)
            free(L);
        if(R!=NULL)
            free(R);
    }else{
        memcpy(L, base+low*size, n1*size);
        memcpy(R, base+(pivot+1)*size, n2*size);
        size_t i = 0, j = 0, k;
        
        for(k = low; k<=high; k++){
            if(i < n1 && (j >= n2 || compar((char*)L + i * size, (char*)R + j * size) <= 0)){
                memcpy(base+k*size,L+i*size,size);
                i++;
            }else{
                memcpy(base+k*size,R+j*size,size);
                j++;
            }
        }
        free(L);
        free(R);
    }
}

/**
 * @brief Recursively sorts an array using merge_sort.
 *
 * This function divides the array into two halves, recursively sorts them,
 * and then merges them back using the merge() function.
 * It ends if the array has 1 or less elements.
 *
 * @param base Pointer to the array to be sorted.
 * @param size Size of each element in the array (in bytes).
 * @param low Starting index of the subarray.
 * @param high Ending index of the subarray.
 * @param compar Pointer to a comparison function for the elements.
 *
 * @see merge()
 */
void merge_sort_recursive(void *base, size_t size, size_t low, size_t high, int (*compar)(const void*, const void*)){
    if(low<high){
        size_t pivot=(low+high)/2;
        merge_sort_recursive(base, size, low, pivot, compar);
        merge_sort_recursive(base, size, pivot+1, high, compar);
        merge(base,size,low,pivot,high,compar);
    }
}
/**
 * @brief Starts the recursive merge_sort algorithm.
 *
 * This function validates the parameters and calls merge_sort_recursive()
 * to sort the array.
 * It ends if the number of elements is 1 or less.
 *
 * @param base Pointer to the array to be sorted.
 * @param nitems Number of elements in the array.
 * @param size Size of each element in the array (in bytes).
 * @param compar Pointer to a comparison function for the elements.
 *
 * @note The `compar` function must me defined by user.
 * The comparison function should return:
 *       - A value < 0 if the first element is less than the second.
 *       - 0 if the elements are equal.
 *       - A value > 0 if the first element is greater than the second.
 *
 * @see merge_sort_recursive()
 */
void merge_sort(void *base, size_t nitems, size_t size, int (*compar)(const void*, const void*)){
    if(nitems>1&&base!=NULL&&size>0&&compar!=NULL&&sizeof(base) != 0)
        merge_sort_recursive(base, size, 0, nitems-1, compar);
}
/**
 * @brief Swaps two elements in an array.
 *
 * This utility function uses a temporary global variable `t` to swap the
 * contents of two elements in the array. The size of each element must be
 * specified in bytes.
 *
 * @param x Pointer to the first element.
 * @param y Pointer to the second element.
 * @param size Size of each element (in bytes).
 *
 * @see t
 */
void sw(void *x, void *y, size_t size){
    memcpy(t, x, size);
    memcpy(x, y, size);
    memcpy(y, t, size);
}
/**
 * @brief Partitions an array around a pivot element.
 *
 * This function rearranges elements in the subarray [low, high] so that all
 * elements less than the pivot are on the left of it. The pivot is chosen as the last
 * element of the subarray.
 *
 * @param base Pointer to the array to be partitioned.
 * @param size Size of each element in the array (in bytes).
 * @param low Starting index of the subarray.
 * @param high Ending index of the subarray.
 * @param compar Pointer to a comparison function for the elements.
 * @return The index of the pivot element after partitioning.
 *
 * @see quick_sort_r()
 */
size_t part(void *base, size_t size, size_t low, size_t high, int (*compar)(const void*, const void*)){
    void *pivot = base + high * size;
    size_t i=low-1;
    for(size_t j=low; j<high; j++){
         if(compar(base+j*size, pivot)<0){
             i++;
             if(i!=j)
                sw(base+i*size, base+j*size, size);
       }
    }
    sw(base+(i+1)*size, pivot, size);
    return i+1;
}
/**
 * @brief Recursively sorts subarrays using quick_sort.
 *
 * The function sorts subarrays defined by the function part. Using the pivot
 * returned by the function part, it continues to sort each subarray until
 * the subarray has one or less elements.
 *
 * @param base Pointer to the array to be sorted.
 * @param size Size of each element in the array (in bytes).
 * @param low Starting index of the subarray.
 * @param high Ending index of the subarray.
 * @param compar Pointer to a comparison function for the elements.
 */
void quick_sort_r(void *base, size_t size, size_t low, size_t high, int (*compar)(const void*, const void*)){
    if(low<high){
        size_t pivot=part(base, size, low, high, compar);
        if(pivot>1)
            quick_sort_r(base, size, low, pivot-1, compar);
        quick_sort_r(base, size, pivot+1, high, compar);
    }
}
/**
 * @brief Starts the recursive quick_sort algorithm.
 *
 * This function validates the parameters, allocates memory for the temporary
 * variable `t`, and calls quick_sort_r() to sort the array. The memory for `t`
 * is freed after sorting is complete.
 *
 * @param base Pointer to the array to be sorted.
 * @param nitems Number of elements in the array.
 * @param size Size of each element in the array (in bytes).
 * @param compar Pointer to a comparison function for the elements.
 *
 * @throws If memory allocation fails the program exits with an error code.
 *
 * @note The `compar` function must me defined by user.
 * The comparison function should return:
 *       - A value < 0 if the first element is less than the second.
 *       - 0 if the elements are equal.
 *       - A value > 0 if the first element is greater than the second.
 *
 * @see quick_sort_r(), t
 */
void quick_sort(void *base, size_t nitems, size_t size, int (*compar)(const void*, const void*)){
    if(nitems>1&&base!=NULL&&size>0&&compar!=NULL&&sizeof(base) != 0){
        t = malloc(size);
        if(t==NULL){
            perror("malloc failed");
        }else{
            quick_sort_r(base, size, 0, nitems-1, compar);
            free(t);
        }
    }
}
