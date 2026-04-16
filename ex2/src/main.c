/**
 *@file main.c
 *
 *@brief This file is used to interact with the edit_distance.h library.
 *
 *The implementations in this file are:
 *-record structure used to read data from a dictionary.
 *-record structure used to contain the suggested corrected words.
 *-function that displays information about this file and how to use it.
 *-function that reads a dictionary from a given file.
 *-function that prints the suggested and corrected words.
 *-function that removes punctuation after every word.
 *-function that reads from the file to be corrected.
 *The syntax to use this program is: "main [path to dictionary file] [path to file to be corrected]".
 *To see further details call "main -help"
 *
 *@note The dictionary file is a file that contains some words 
 *@note The file to be corrected is a file that contains a text with orthography errors
 *@note To compile the program, call `make all` or `make makeMain` in `ex2/`
 *
 *@author
 *Davide Giaccherini, Francesco Gaia
 *@see edit_distance.c, edit_distance.h
*/
#include <stdio.h>
#include <stdlib.h>
#include "../include/edit_distance.h"
#include <string.h>
#include <ctype.h>
/**
 *@brief This macro indicates the maximun amount of words that will be shown as suggestions
 */
#define MAX_SUGGESTIONS 10
/**
 *@brief Structure used to get dictionary elements.
 *
 *This struct is used to store in a `dictionary` array the data read from the dictionary file.
 */
typedef struct word{
    char elem[128]; ///< String used to store the word
}myDictionary;
/**
 *@brief Structure used to save the most similar words.
 *
 *This struct is used to store in a `suggestions struct` the most similar words compared with a given word.
 */
typedef struct suggestions{
    char w_suggestions[MAX_SUGGESTIONS][128]; ///< Array that saves up to MAX_SUGGESTIONS words.
    int n_suggestions; ///< The number of words saved at the moment.
    int min_distance; ///< The minimum distance of the saved words.
}wordSuggestions;

void printHelp();
myDictionary* readDictionary(FILE* infile, int* dictionarySize);
void printSuggestions(char* word);
void removePunctuation(const char* input, char* output);
void fixText(FILE* infile, myDictionary* dictionary, int size);
/**
 *@brief global variable used to store similiar words.
 */
wordSuggestions suggestions;
/**
 *@brief main function of the program.
 *
 *The function opens the specified input files, uses an algorithm to create the dictionary, then reads the file and saves the most similar words to the found ones.
 *
 *@param argc number of command-line arguments
 *@param argv array containing the command-line arguments
 *@return 0 if the program completes successfully, non-zero in case of an error
 *
 *@throws If the command-line arguments are incorrect, the program exits with an error code.
 */
int main(int argc, char* argv[]){
    
    if(argc == 3){
        FILE* dictionary_file = fopen(argv[1],"r");
        if(dictionary_file == NULL){
            perror("Error opening input file");
            exit(1);
        }
        FILE* correctme_file = fopen(argv[2],"r");
        if(correctme_file == NULL){
            perror("Error opening input file");
            exit(1);
        }
        int size;
        myDictionary* dictionary = readDictionary(dictionary_file, &size);
        fixText(correctme_file, dictionary, size);
        free(dictionary);
    }else{
        if(argc == 2 && strcmp(argv[1],"-help")==0){
            printHelp();
        }else{
            printf("Wrong arguments");
            exit(1);
        }
    }
    
    return 0;
}
/**
 *@brief displays information about the program
 *
 *Function used to print important information about the program. The printed information includes:
 *-the purpose of the program.
 *-how to correctly call and use the program.
 */
void printHelp(){
    
    printf("This program calculates the minimum edit distance between:\n");
        printf("- Each word in a given file\n");
        printf("- The words in a specified dictionary\n\n");
        printf("The program employs dynamic programming to determine the minimum edit distance.\n");
        printf("Additionally, it displays similar words (10 by default) for each word in the file to be corrected.\n\n");
        printf("All punctuation characters are ignored during processing, and the output is displayed in the terminal.\n\n");
        printf("Input parameters:\n");
        printf("1. Path to the dictionary file\n");
        printf("2. Path to the file to be corrected\n\n");
        printf("Usage:\n");
        printf("To run the program, use the following syntax:\n");
        printf("    main [PATH TO DICTIONARY FILE] [PATH TO FILE TO BE CORRECTED]\n");
        printf("You can also use:\n");
        printf("    main -help\n");
        printf("to display this help screen.\n");
}
/**
 *@brief reads the dictionary file, saves the words, and returns the dictionary.
 *
 *@param infile is the file that must be read.
 *@param dictionarySize is the dictionary size passed by reference.
 *@return the dictionary array filled with the words from the dictionary file.
 *
 *@note every time the dictionary is filled, its size is duplicated.
 *@throws If realloc or malloc fail, the program exits with an error code.
 *@see struct myDictionary
 */
myDictionary* readDictionary(FILE* infile, int* dictionarySize){
    
    int size = 1024;
    myDictionary* dictionary = malloc(sizeof(myDictionary)*size);
    if(dictionary == NULL){
        perror("Malloc error");
        exit(1);
    }
    int i;
    for(i=0; i<size && fscanf(infile,"%s",dictionary[i].elem)!=EOF; i++){
        if(i==(size-1)){
            size*=2;
            dictionary = realloc(dictionary,sizeof(myDictionary)*size);
            if(dictionary == NULL){
                perror("realloc error");
                exit(EXIT_FAILURE);
            }
        }
    }
    *dictionarySize = i;
    if(i!=0){
        if(i<size){
            dictionary = realloc(dictionary,sizeof(myDictionary)*i);
            if(dictionary == NULL){
                perror("realloc error");
                exit(EXIT_FAILURE);
            }
        }
    }
    fclose(infile);
    return dictionary;
}
/**
 *@brief prints the words and their most similar suggestions and the edit distance between them.
 *
 *@param word pointer to word string.
 *
 *@see struct myDictionary, struct suggestions, fixText().
 */
void printSuggestions(char* word){
    printf("Word : %s\n", word);
    printf("Minimum edit distance : %d\n", suggestions.min_distance);
    printf("Similar words: ");
    for(int i=0; i<suggestions.n_suggestions; i++){
        printf("%s ", suggestions.w_suggestions[i]);
    }
    printf("\n\n");
}
/**
 *@brief removes punctuation from the given words.
 *
 *@param input is the string that must be read.
 *@param output is the string without punctuation after the execution.
 *@see fixText().
 */
void removePunctuation(const char* input, char* output){
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum((unsigned char)input[i])) { ///< cast to unsigned char to avoid anomaly of function
            output[j] = input[i];
            j++;
        }
    }
        output[j] = '\0'; ///< Terminate the string
}
/**
 *@brief reads and compares the text with the dictionary and chooses the most similar words for each word to be saved.
 *
 *@param infile is the file that must be read.
 *@param dictionary is the struct of words contained in the dictionary file.
 *@param size size of the dictionary
 *
 *@see struct myDictionary, struct suggestions, removePunctuation(), printSuggestions().
 */
void fixText(FILE* infile, myDictionary* dictionary, int size){
    char word[128];
    char filtered_word[128];
    int distance;
    if(size > 0){
        while(fscanf(infile,"%s",word)!=EOF){
            removePunctuation(word, filtered_word);
            for(int i=0; i<size; i++){
                distance = edit_distance_dyn(filtered_word, dictionary[i].elem);
                if(i == 0){
                    suggestions.min_distance = distance;
                    strcpy(suggestions.w_suggestions[0],dictionary[i].elem);
                    suggestions.n_suggestions = 1;
                }
                if(distance == 0){
                    suggestions.min_distance = 0;
                    strcpy(suggestions.w_suggestions[0],dictionary[i].elem);
                    suggestions.n_suggestions = 1;
                    break;
                }else if(distance == suggestions.min_distance && suggestions.n_suggestions < MAX_SUGGESTIONS){
                    strcpy(suggestions.w_suggestions[suggestions.n_suggestions],dictionary[i].elem);
                    suggestions.n_suggestions += 1;
                }else if(distance < suggestions.min_distance){
                    suggestions.min_distance = distance;
                    strcpy(suggestions.w_suggestions[0],dictionary[i].elem);
                    suggestions.n_suggestions = 1;
                }
            }
            printSuggestions(filtered_word);
        }
        fclose(infile);
    }
}

