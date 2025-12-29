#ifndef HASH_H
#define HASH_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define SUCCESS 0          // Macro for successful return value
#define FAILURE -1         // Macro for failure return value
#define LIST_EMPTY 2       // Macro indicating list is empty

// Structure for main node of database
typedef struct main_node
{
    char word[20];         // Stores the word
    int filecount;         // Number of files in which the word appears
    struct main_node *mlink;   // Pointer to next main node
    struct sub_node *slink;    // Pointer to first sub node
} Mnode;

// Structure for sub node of database
typedef struct sub_node
{
    int wordcount;         // Number of times word appears in file
    char fname[20];        // Stores filename
    struct sub_node *slink;    // Pointer to next sub node
} Snode;

// Structure for list of input files
typedef struct list_node
{
    char file[20];         // Stores filename from command line
    struct list_node *llink;   // Pointer to next filename node
} Slist;

/* Function prototypes */

// Function to create database from file list
int create_database(Slist **head, Mnode *arr[]);

// Function to read and validate command-line arguments
int read_and_validate(char *argv[], int argc, Slist **head);

// Function to check if a filename already exists in list
int Compare(Slist **head, char *fname);

// Function to create a main node for a word
Mnode *create_Mainnode(char *word, char *fname);

// Function to create a sub node for a file
Snode *create_Subnode(char *fname);

// Function to display the entire database
int display_database(Mnode *arr[]);

// Function to search for a word in database
int search_database(Mnode *arr[]);

// Function to save database to file
int save_database(Mnode *arr[]);

// Function to update the wordcount of a specific word and file
int update_database(Mnode *arr[]);

// Function to clear unwanted input from buffer
void clear_input_buffer();

#endif