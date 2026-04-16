/**
 *@file edit_distance.h
 *
 *@brief This file contains the prototypes for functions to calculate the edit distance between two given strings.
 *
 *This header file defines two methods to compute the edit distance: a standard recursive implementation and an optimized dynamic programming approach.
 *
 *The edit distance is determined by considering two operations:
 *- insertion of a character
 *- removal of a character
 *
 *@note The `edit_distance_dyn()` function uses dynamic programming.
 *
 *@authors
 *Davide Giaccherini, Francesco Gaia
 *@see edit_distance.c
 */
#ifndef EDIT_DISTANCE_H
#define EDIT_DISTANCE_H

/**
 *@brief Computes the edit distance between two strings using recursion.
 *
 *The function `edit_distance()` calculates the edit distance between two strings recursively.
 *
 *@param s1 Pointer to the first string.
 *@param s2 Pointer to the second string.
 *
 *@return The minimum number of operations required to transform the second string into the first string (edit distance).
 *
 *@note Returns 0 if both strings are NULL.
 *@note If only one string is NULL, the length of the non-NULL string is returned.
 *
 *@warning This function does not use dynamic programming, and its time complexity is exponential.
 */
int edit_distance(const char *s1, const char* s2);

/**
 *@brief Computes the edit distance between two strings using dynamic programming.
 *
 *The function `edit_distance_dyn()` calculates the edit distance between two strings using dynamic programming to optimize performance.
 *
 *@param s1 Pointer to the first string.
 *@param s2 Pointer to the second string.
 *
 *@return The minimum number of operations required to transform the second string into the first string (edit distance).
 */
int edit_distance_dyn(const char *s1, const char* s2);

#endif /* EDIT_DISTANCE_H */
