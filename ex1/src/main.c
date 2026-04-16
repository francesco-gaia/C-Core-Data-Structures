/**
 *@file main.c
 *
 *@brief This file is used to interact with the Array_sort.h library. It represents the "consumer" program.
 *
 *This implementations in this file are:
 *-record structure used to read data from a dataset.
 *-function that displays informations about this file, and how to use it.
 *-functions to interact with a user-defined .csv file. The functions allow reading from a .csv file, and dumping the sorting result in another .csv file.
 *-functions to sort the given dataset using a given sorting parameter.
 *The syntax to use this program is: "main [path to input file] [path to output file] [sorting parameter] [algorithm choice]".
 *To see further details call "main -help"
 *
 *@note Sorting parameters: 1 = field1 (string), 2 = field2 (integer), 3 = field3 (double).
 *@note Algorithm choices: 1 = mergesort, 2 = quicksort.
 *@note Calling the program with `-help` will display usage informations.
 *@note To compile the program, call `make all` or `make makeMain` in `ex1/`
 *
 *@author
 *Davide Giaccherini, Francesco Gaia
 *@see Array_sort.h, Array_sort.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/Array_sort.h"
#include <time.h>
/**
 *@brief Structure used to store data from .csv file
 *
 *This struct is used to store in a `record` array the data read from the .csv file.
 *It will also be used to dump the data in the output file.
 *The .csv file structure must be the following: `ID`,`field1`,`field2`,`field3``\n`.
 */
typedef struct my_record{
    
    int ID; ///< element ID
    char field1[512]; ///<  first field, type char*
    int field2; ///< second field, type int
    double field3; ///< third field, type double
}record;

void printHelp();
int comparInteger(const void* elem1, const void* elem2);
int comparString(const void* elem1, const void* elem2);
int comparDouble(const void* elem1, const void* elem2);
record* readfile(FILE* infile, size_t* recordSize);
void dumpData(FILE* outfile, record* myRecords, size_t recordSize);
void sort_records(FILE *infile, FILE *outfile, size_t field, size_t algo);
/**
 *@brief main function of the program.
 *
 *The function opens the specified input and output files, uses the sorting algorithm chosen by the user to sort the data stored in the input file, and dumps the sorting result in the output file.
 *
 *@param argc number of command-arguments
 *@param *argv array containing the command-line arguments
 *@return 0 if the program completes succesfully, non-zero in case of an error
 *
 *@throws If the command-line arguments are incorrect, the program exits with an error code.
 */
int main(int argc, char* argv[]){
    
    if(argc==5&&atoi(argv[3])>0&&atoi(argv[3])<4&&atoi(argv[4])>0&&atoi(argv[4])<3){
        
        FILE* infile = fopen(argv[1],"r");
        if(infile == NULL){
            perror("Error opening input file");
            exit(1);
        }
        
        FILE* outfile = fopen(argv[2],"w");
        if(outfile == NULL){
            perror("Error opening output file");
            exit(1);
        }
        
        sort_records(infile, outfile, atoi(argv[3]), atoi(argv[4]));
        
        fclose(outfile);
    }else{
        
        if(argc == 2 && strcmp(argv[1],"-help")==0){
            printHelp();
            exit(0);
        }else{
            
            printf("Wrong arguments");
            exit(1);
        }
        
        return 0;
    }
}
/**
 *@brief displays informations about the program
 *
 *Function used to print imortant informations about the program. The printed informations include:
 *-the purpse of the program.
 *-how to correctly call and use the program.
 */
void printHelp(){
    
    printf("\nThis program is used to sort datasets, using mergesort or quicksort.\nThe dataset must be stored in a .csv file. The output will be dumped in a .csv file. Both files have to be specified by user.\nThe dataset has to be in this form: (int)ID,(char*)field1,(int)field2,(double)field3\\n\nThe right syntax to use for this program is: main.c [path to input file] [path to output file] [sorting parameter] [algorithm choice].\nSorting parameter can be 1, 2, 3. Each number corresponds to a field of the dataset:\n1  field1  (char*)\n2  field2  (int)\n3  field3  (double)\nAlgorithm choice can be 1, 2. Each number simbolizes the algorithm that has to be used:\n1  mergesort\n2  quicksort\n");
}
/**
 *@brief compares two elements, considered to be of Integer type.
 *
 *The function compares if `elem1` is equal, greater or lower than `elem2`.
 *
 *@param elem1 pointer to first element
 *@param elem2 pointer to second element
 *@return 1 if `elem1` is greater than `elem2`, 0 if they are equal, -1 if `elem1` is lower than `elem2`
 *
 *@note this function is only used when sorting `field2` field
 *@warning this function only compares `field2` elements. It ignores other fields.
 *@see struct my_record
 */
int comparInteger(const void* elem1, const void* elem2){
    
    record e1 = *(record*)elem1;
    record e2 = *(record*)elem2;
    int ret = 0;
    
    if(e1.field2>e2.field2)
        ret = 1;
    else{
        if(e1.field2<e2.field2)
            ret = -1;
    }
    return ret;
}
/**
 *@brief compares two elements, considered to be of char* type.
 *
 *The function compares if `elem1` is equal, greater or lower than `elem2`.
 *
 *@param elem1 pointer to first element
 *@param elem2 pointer to second element
 *@return 1 if `elem1` is greater than `elem2`, 0 if they are equal, -1 if `elem1` is lower than `elem2`
 *
 *@note this function is only used when sorting `field1` field
 *@warning this function only compares `field1` elements. It ignores other fields.
 *@see struct my_record
 */
int comparString(const void* elem1, const void* elem2){
    
    record e1 = *(record*)elem1;
    record e2 = *(record*)elem2;
    int ret = 0;
    
    if(strcmp(e1.field1,e2.field1)>0)
        ret = 1;
    else{
        if(strcmp(e1.field1,e2.field1)<0)
            ret = -1;
    }
    return ret;
}
/**
 *@brief compares two elements, considered to be of Integer type.
 *
 *The function compares if `elem1` is equal, greater or lower than `elem2`.
 *
 *@param elem1 pointer to first element
 *@param elem2 pointer to second element
 *@return 1 if `elem1` is greater than `elem2`, 0 if they are equal, -1 if `elem1` is lower than `elem2`
 *
 *@note this function is only used when sorting `field3` field
 *@warning this function only compares `field3` elements. It ignores other fields.
 *@see struct my_record
 */
int comparDouble(const void* elem1, const void* elem2){
    
    record e1 = *(record*)elem1;
    record e2 = *(record*)elem2;
    int ret = 0;
    
    if(e1.field3>e2.field3)
        ret = 1;
    else{
        if(e1.field3<e2.field3)
            ret = -1;
    }
    return ret;
}
/**
 *@brief reads from given file and stores the data in a "record" array
 *
 *The function reads from file until the EOF. It also vaildates the format of the given file.
 *It allocates enough memory to store all the data. The array size starts at 1024. If all the space is occupied, the array size is multiplied by 2. When reading is over the array is resized to the correct dimension.
 *
 *@param infile pointer to input FILE object
 *@param recordSize size of the record array
 *@returns the pointer to a record object, containing the data from file. It also returns using *recordSize the size of the final array.
 *
 *@throws If memory allocation fails or the file format is incorrect, the program exits with an error code.
 *
 *@see sort_records()
 */
record* readfile(FILE* infile, size_t* recordSize){
    size_t size = 1<<10; //initial size
    record* myRecords = (record*)malloc(sizeof(record)*(size));
    if(myRecords == NULL){
        perror("malloc error");
        exit(EXIT_FAILURE);
    }
    size_t i;
    for(i=0;!feof(infile)&&fscanf(infile,"%d,%[^,],%d,%lf\n",&myRecords[i].ID,myRecords[i].field1,&myRecords[i].field2,&myRecords[i].field3)==4;i++){
        if(i==(size-1)){
            size *= 2;
            myRecords = realloc(myRecords,sizeof(record)*(size)); //every 100000 records, new space is created
            if(myRecords == NULL){
                perror("realloc error");
                exit(EXIT_FAILURE);
            }
        }
    }
    if(!feof(infile)){
        printf("Incorrect data format");
        exit(1);
    }
    *recordSize = i;
    if(i!=0){
        if(i<size){
            myRecords = realloc(myRecords,sizeof(record)*i); //avoid waste of unused memory
            if(myRecords == NULL){
                perror("realloc error");
                exit(EXIT_FAILURE);
            }
        }
    }
    fclose(infile);
    return myRecords;
}
/**
 *@brief dumps the sorting result in given output file
 *
 *The function prints in the output file the final sorting result.
 *
 *@param outfile pointer to output FILE object
 *@param myRecords pointer to array of struct my_records
 *@param recordSize size of the array
 *
 *@see sort_records()
 */
void dumpData(FILE* outfile, record* myRecords, size_t recordSize){
    
    for(size_t i=0; i<recordSize; i++){
        
        fprintf(outfile,"%d,%s,%d,%lf\n",myRecords[i].ID,myRecords[i].field1,myRecords[i].field2,myRecords[i].field3);
    }
    fclose(outfile);
}
/**
 *@brief manages the sorting process
 *
 *The function uses readfile() to read from file. Then it calls the selected sorting algorithm using the selected sorting parameter.
 *It also calls dumpData() to dump in output file the sorting result.
 *The function also keeps track of the sorting time, printing the total time used to sort.
 *
 *@param infile pointer to input FILE object
 *@param outfile pointer to output FILE object
 *@param field sorting parameter
 *@param algo sorting algorithm to be used
 *
 *@see dumpData(), readfile()
 */
void sort_records(FILE *infile, FILE *outfile, size_t field, size_t algo){
    
    size_t arrSize;
    record* myRecords = readfile(infile,&arrSize);
    int (*selectedFunction)(const void*, const void*);
    
    if(arrSize !=0){
        switch(field){
                
            case 1:
                selectedFunction = comparString;
                break;
            case 2:
                selectedFunction = comparInteger;
                break;
            case 3:
                selectedFunction = comparDouble;
                break;
        }
        clock_t inizio = clock();
        if(algo == 1)
            merge_sort((void*)myRecords, arrSize, (size_t)sizeof(record), selectedFunction);
        else
            quick_sort((void*)myRecords, arrSize, (size_t)sizeof(record), selectedFunction);
        clock_t fine = clock();
        
        double tempo_trascorso = ((double)(fine - inizio)) / CLOCKS_PER_SEC;
        
        printf("Tempo di sorting: %lf", tempo_trascorso);
        
        dumpData(outfile, myRecords, arrSize);
        
    }
}
