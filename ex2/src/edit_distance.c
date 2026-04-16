/**
 *@file edit_distance.c
 *
 *@brief Contains the implementations of `edit_distance()` and `edit_distance_dyn()`.
 *
 *This file implements the `edit_distance()` and `edit_distance_dyn()` functions, which calculate the edit distance
 *between two strings using a recursive approach and a dynamic programming approach, respectively.
 *
 *@note The `edit_distance_dyn()` function uses memoization for optimization.
 *
 *@authors
 *Davide Giaccherini, Francesco Gaia
 *@see edit_distance.h
 */
#include "../include/edit_distance.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <strings.h>
#include <ctype.h>
#include <limits.h>
/**
 *@brief Finds the minimum value among three integers.
 *
 *This utility function calculates the minimum value of three integers and is used
 *by both the `edit_distance()` and `edit_distance_dyn()` functions.
 *
 *@param no_op First value.
 *@param canc Second value.
 *@param ins Third value.
 *
 *@return The minimum value among the three parameters.
 *
 *@note The function only handles integer values.
 *@warning May return `INT_MAX` if no valid minimum is found.
 */
int find_min(int no_op, int canc, int ins){
    int min = INT_MAX;
        if (no_op != INT_MAX && no_op < min)
            min = no_op;
        if (canc != INT_MAX && canc < min)
            min = canc;
        if (ins != INT_MAX && ins < min)
            min = ins;

        return min;
}
/**
 *@brief Computes the edit distance between two strings recursively.
 *
 *The `edit_distance()` function calculates the edit distance recursively without optimization.
 *It finds the minimum number of operations required to transform the second string into the first string.
 *
 *@param s1 Pointer to the first string.
 *@param s2 Pointer to the second string.
 *
 *@return The edit distance between the two strings.
 *
 *@note Returns 0 if both strings are NULL. If one string is NULL, it returns the length of the non-NULL string.
 *@warning This function does not use dynamic programming, resulting in an exponential time complexity.
 *@see `find_min()`, `edit_distance.h`
 */
int edit_distance(const char *s1, const char* s2){
    int ret = 0;
    int no_op;
    int canc;
    int ins;
    if(s1 != NULL && s2 != NULL){
        if(s1[0]=='\0' || s2[0]=='\0'){
            if(strlen(s1) == 0)
                ret = strlen(s2);
            else
                ret = strlen(s1);
        }else{
            if(tolower(s1[0]) == tolower(s2[0]))
                no_op = edit_distance(s1+1,s2+1);
            else
                no_op = INT_MAX;
            canc = 1 + edit_distance(s1,s2+1);
            ins = 1 + edit_distance(s1+1,s2);
            ret = find_min(no_op,canc,ins);
        }
    }else{
        if(s1 == NULL && s2 != NULL)
            ret = strlen(s2);
        else if(s1 != NULL && s2 == NULL)
            ret = strlen(s1);
    }
    return ret;
}
/**
 *@brief Auxiliary function for dynamic programming-based edit distance calculation.
 *
 *The `edit_distance_rec()` function performs recursive computation of the edit distance,
 *using a memoization table to store intermediate results and avoid redundant calculations.
 *
 *@param s1 Pointer to the first string.
 *@param s2 Pointer to the second string.
 *@param len1 Current length of the first string.
 *@param len2 Current length of the second string.
 *@param dm matrix used as a memoization table.
 *
 *@return The edit distance between the two strings up to the given lengths.
 *
 *@note This function is called internally by `edit_distance_dyn()` and is not meant for external use.
 *@see `find_min()`, `edit_distance_dyn()`
 */
int edit_distance_rec(const char *s1, const char *s2, int len1, int len2, int** dm){
    int ret = 0;
    int no_op;
    int canc;
    int ins;
    if(len1 == 0 || len2 == 0){
            if(len1 == 0)
                ret = len2;
            else
                ret = len1;
        }else{
            if(dm[len1][len2] != -1)
                ret = dm[len1][len2];
            else{
                if(tolower(s1[0]) == tolower(s2[0]))
                    no_op = edit_distance_rec(s1+1,s2+1,len1-1,len2-1,dm);
                else
                    no_op = INT_MAX;
                canc =1 + edit_distance_rec(s1,s2+1, len1, len2-1, dm);
                ins = 1 +edit_distance_rec(s1+1,s2, len1-1, len2, dm);
                dm[len1][len2]=find_min(no_op, canc, ins);
                ret = dm[len1][len2];
            }
        }
        return ret;
}
/**
 *@brief Computes the edit distance between two strings using a dynamic programming approach.
 *
 *The `edit_distance_dyn()` function calculates the edit distance efficiently by building a
 *memoization table to store intermediate results, avoiding redundant computations.
 *
 *@param s1 Pointer to the first string.
 *@param s2 Pointer to the second string.
 *
 *@return The edit distance between the two strings.
 *
 *@throws If memory allocation fails the program exits with an error code.
 *
 *@note Dynamically allocates memory for a 2D array.
 *@see `edit_distance_rec()`, `edit_distance.h`
 */
int edit_distance_dyn(const char *s1, const char* s2){
    int ret = 0;
    if(s1 != NULL && s2 != NULL){
        int len1=strlen(s1);
        int len2=strlen(s2);
        int** dm=(int**)malloc((len1+1)*sizeof(int*));
        if(dm == NULL){
            printf("malloc error");
            exit(1);
        }
        for(int i=0; i<=len1; i++){
            dm[i]=(int*)malloc((len2+1)*sizeof(int));
            if(dm[i] == NULL){
                printf("malloc error");
                exit(1);
            }
            for(int j=0; j<=len2; j++){
                dm[i][j]=-1;
            }
        }
        ret=edit_distance_rec(s1, s2, len1, len2, dm);
        for(int i=0; i<=len1; i++){
            free(dm[i]);
        }
        free(dm);
    }else{
        if(s1 == NULL && s2 != NULL)
            ret = strlen(s2);
        else if(s1 != NULL && s2 == NULL)
            ret = strlen(s1);
    }
    return ret;
}
