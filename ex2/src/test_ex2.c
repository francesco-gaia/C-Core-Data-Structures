/**
 *@file test_ex2.c
 *
 *@brief  This file is used as an automatic test to check if the library `edit_distance.h` is working as intended
 *
 *This file contains:
 *-test functions for `edit_distance()` (null string, empty strings, same strings, different strings).
 *-test functions for `edit_distance_dyn()`(null string, empty strings, same strings, different strings).
 *
 *@author
 *Davide Giaccherini, Francesco Gaia
 *
 *@note To compile the program, call `make all` or `make makeTest` in `ex2/`
 *
 *@see edit_distance.h, edit_distance.c
 */
#include "../include/edit_distance.h"
#include <stdio.h>
#include <assert.h>

void null_string();
void empty_string();
void same_string();
void edit_string();

void null_string_dyn();
void empty_string_dyn();
void same_string_dyn();
void edit_string_dyn();
/**
 *@brief main part of the test suit
 *
 *Main calls the test functions
 */
int main(){
	null_string();
	empty_string();
	same_string();
	edit_string();
	null_string_dyn();
	empty_string_dyn();
	same_string_dyn();
	edit_string_dyn();
	return 0;
}
/**
 *@brief tests the `edit_distance()` function with a NULL string and a valid string
 *
 *Function tests if the correct edit distance is returned
 *
 *@throws assert() stops the test suite if the edit distance returned is incorrect
 */
void null_string(){
	char *s1="ciao";
	assert(edit_distance(s1, NULL)==4);
}
/**
 *@brief tests the `edit_distance()` function with two empty strings
 *
 *Function tests if the correct edit distance is returned
 *
 *@throws assert() stops the test suite if the edit distance returned is incorrect
 */
void empty_string(){
	char *s1="";
	char *s2="";
	assert(edit_distance(s1, s2)==0);
}
/**
 *@brief tests the `edit_distance()` function with two equal strings
 *
 *Function tests if the correct edit distance is returned
 *
 *@throws assert() stops the test suite if the edit distance returned is incorrect
 */
void same_string(){
	char *s1="ciao";
	char *s2="ciao";
	assert(edit_distance(s1, s2)==0);
}
/**
 *@brief tests the `edit_distance()` function with two different strings
 *
 *Function tests if the correct edit distance is returned
 *
 *@throws assert() stops the test suite if the edit distance returned is incorrect
 */
void edit_string(){
	char *s1="faramir";
	char *s2="angmar";
	assert(edit_distance(s1, s2)==7);
}
/**
 *@brief tests the `edit_distance_dyn()` function with a NULL string and a valid string
 *
 *Function tests if the correct edit distance is returned
 *
 *@throws assert() stops the test suite if the edit distance returned is incorrect
 */
void null_string_dyn(){
	char *s1="ciao";
	assert(edit_distance_dyn(s1, NULL)==4);
}
/**
 *@brief tests the `edit_distance_dyn()` function with two empty strings
 *
 *Function tests if the correct edit distance is returned
 *
 *@throws assert() stops the test suite if the edit distance returned is incorrect
 */
void empty_string_dyn(){
	char *s1="";
	char *s2="";
	assert(edit_distance_dyn(s1, s2)==0);
}
/**
 *@brief tests the `edit_distance_dyn()` function with two equal strings
 *
 *Function tests if the correct edit distance is returned
 *
 *@throws assert() stops the test suite if the edit distance returned is incorrect
 */
void same_string_dyn(){
	char *s1="ciao";
	char *s2="ciao";
	assert(edit_distance_dyn(s1, s2)==0);
}
/**
 *@brief tests the `edit_distance_dyn()` function with two different strings
 *
 *Function tests if the correct edit distance is returned
 *
 *@throws assert() stops the test suite if the edit distance returned is incorrect
 */
void edit_string_dyn(){
	char *s1="faramir";
	char *s2="angmar";
	assert(edit_distance_dyn(s1, s2)==7);
}




