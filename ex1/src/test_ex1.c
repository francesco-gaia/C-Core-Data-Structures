/**
 *@file test_ex1.c
 *
 *@brief  This file is used as an automatic test to check if the library `Array_sort.h` is working as intended
 *
 *This file contains:
 *-test functions for merge sort (empy array, null array, array to sort, array with same elements).
 *-test functions for quick sort (empy array, null array, array to sort, array with same elements).
 *-compare function, used to compare elements in the array.
 *The test array is always filled with Integer elements, so the compare functions compares Integer elements
 *
 *@author
 *Davide Giaccherini, Francesco Gaia
 *
 *@note To compile the program, call `make all` or `make makeTest` in `ex1/`
 *
 *@see Array_sort.h, Array_sort.c
 */
#include <stdio.h>
#include "../include/Array_sort.h"
#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>

void test_empty_array_mergeSort();
void test_empty_array_quickSort();
void test_null_array_mergeSort();
void test_null_array_quickSort();
void test_sort_array_mergeSort();
void test_sort_array_quickSort();
void test_equal_array_mergeSort();
void test_equal_array_quickSort();
int compare(const void* elem1, const void* elem2);
/**
 *@brief main part of the test suit
 *
 *Main calls the test functions
 */
int main(){
    
    test_empty_array_mergeSort();
    test_empty_array_quickSort();
    test_null_array_mergeSort();
    test_null_array_quickSort();
    test_sort_array_mergeSort();
    test_sort_array_quickSort();
    test_equal_array_mergeSort();
    test_equal_array_quickSort();
    return 0;
}
/**
 *@brief compares two elements `elem1` and `elem2`
 *
 *The function compares if `elem1` is equal, greater or lower than `elem2`.
 *
 *@param *elem1 pointer to first element
 *@param *elem2 pointer to second element
 *@return 1 if `elem1` is greater than `elem2`, 0 if they are equal, -1 if `elem1` is lower than `elem2`
 *@note we assume that the elements are Integers
 */
int compare(const void* elem1, const void* elem2){
    
    int e1 = *(int*)elem1;
    int e2 = *(int*)elem2;
    int ret = 0;
    
    if(e1>e2)
        ret = 1;
    else{
        
        if(e1<e2)
            ret=-1;
    }
    
    return ret;
}
/**
 *@brief tests merge_sort with an empyt array
 *
 *Function tests if merge_sort modifies the empy array
 *
 *@throws assert() stops the test suite if the array is modified
 */
void test_empty_array_mergeSort(){
    
    int array [] = {};
    size_t dimA = 0;
    size_t elem_size = 4;
    merge_sort(array, dimA, elem_size, compare);
    
    assert(sizeof(array) == 0);
}
/**
 *@brief tests quick_sort with an empty array
 *
 *Function tests if quick_sort modifies the empty array
 *
 *@throws assert() stops the test suite if the array is modified
 */
void test_empty_array_quickSort(){
   
   int array [] = {};
   size_t dimA = 0;
   size_t elem_size = 4;
   quick_sort(array, dimA, elem_size, compare);
   
   assert(sizeof(array) == 0);
}
/**
 *@brief tests merge_sort with array with a NULL pointer
 *
 *Function tests if array pointer is changed
 *
 *@throws assert() stops the test suite if the array is modified
 */
void test_null_array_mergeSort(){
    
    int *array = NULL;
    size_t dimA = 0;
    size_t elem_size = 4;
    
    merge_sort(array, dimA, elem_size, compare);
    
    assert(array == NULL);
}
/**
 @brief tests quick_sort with array with a NULL pointer
 *
 *Function tests if array pointer is changed
 *
 *@throws assert() stops the test suite if the array is modified
 */
void test_null_array_quickSort(){
  
  int *array = NULL;
  size_t dimA = 0;
  size_t elem_size = 4;
  
  quick_sort(array, dimA, elem_size, compare);
  
  assert(array == NULL);
}
/**
 *@brief tests merge_sort with an array to be sorted
 *
 *Function tests if array is sorted correctly
 *
 *@throws assert() stops the test suite if the array is not sorted correctly
 */
void test_sort_array_mergeSort(){
    
    size_t dimA = 7;
    size_t elem_size = 4;
    int array [] = {38, 27, 43, 3, 9, 82, 10};
    int result [] = {3, 9, 10, 27, 38, 43, 82};
    
    merge_sort(array, dimA, elem_size, compare);
    
    for(int i=0; i<dimA; i++){
        
        assert(compare((void*)&(array[i]),(void*)&(result[i])) == 0);
    }
}
/**
 *@brief tests quick_sort with an array to be sorted
 *
 *Function tests if array is sorted correctly
 *
 *@throws assert() stops the test suite if the array is not sorted correctly
 */
void test_sort_array_quickSort(){
  
  size_t dimA = 7;
  size_t elem_size = 4;
  int array [] = {38, 27, 43, 3, 9, 82, 10};
  int result [] = {3, 9, 10, 27, 38, 43, 82};
  
  quick_sort(array, dimA, elem_size, compare);
  
  for(int i=0; i<dimA; i++){
      
      assert(compare((void*)&(array[i]),(void*)&(result[i])) == 0);
  }
}
/**
 *@brief tests merge_sort with an array that has equal elements
 *
 *Function tests if the array stayed the same
 *
 *@throws assert() stops the test suite if the array is not sorted correctly
 */
void test_equal_array_mergeSort(){
    
    size_t dimA = 4;
    size_t elem_size = 4;
    int array [] = {9, 9, 9, 9};
    
    merge_sort(array, dimA, elem_size, compare);
    
    for(int i=0; i<dimA; i++){
        
        assert(array[i] == 9);
    }
}
/**
 *@brief tests quick_sort with an array that has equal elements
 *
 *Function tests if the array stayed the same
 *
 *@throws assert() stops the test suite if the array is not sorted correctly
 */
void test_equal_array_quickSort(){
  
  size_t dimA = 4;
  size_t elem_size = 4;
  int array [] = {9, 9, 9, 9};
  
  quick_sort(array, dimA, elem_size, compare);
  
  for(int i=0; i<dimA; i++){
      
      assert(array[i] == 9);
  }
}
    
