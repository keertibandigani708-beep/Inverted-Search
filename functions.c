#include "main.h"    

int read_and_validate(char *argv[], int argc, Slist **head)
{
    if (argc == 1)   // If no files are passed in command line
    {
        printf("No files provided!\n");  // Error message
        return -1;   // Return failure
    }

    for (int i = 1; i < argc; i++)   // Loop through all file arguments
    {
        // Check the file is .txt file or not
        if (strstr(argv[i], ".txt") == NULL)   // If .txt extension not found
        {
            printf("Invalid file extension for: %s\n", argv[i]);  // Error
            return 0;   // Return failure
        }

        // Check if file is present or not
        FILE *fptr = fopen(argv[i], "r");   // Try opening the file
        if (fptr == NULL)   // If file not found
        {
            printf("File not found: %s\n", argv[i]);  // Error message
            return 0;   // Return failure
        }

        // Check if file is not empty
        long size = ftell(fptr);   // Get current file pointer position (0)
        fclose(fptr);              // Close the file

        if (size == 1)   // If size is 1, means empty file (your logic)
        {
            printf("file is empty: %s\n", argv[i]);   // Error message
            return 0;   // Return failure
        }

        Compare(head, argv[i]);  // Add the file to list if not duplicate

        printf("read and validate is successfully: %s\n", argv[i]);  // Success message
    }

    return 0; // success
}

int Compare(Slist **head, char *fname)
{
    Slist *temp = *head;  // Temporary pointer to traverse list

    // if first file
    if (temp == NULL)   // If list is empty
    {
        Slist *new = malloc(sizeof(Slist));   // Allocate new node
        strcpy(new->file, fname);  // Copy filename
        new->llink = NULL;  // Next pointer = NULL
        *head = new;   // New node becomes head
        return SUCCESS;   // Return success
    }

    // check duplicate
    while (temp)   // Traverse the list
    {
        if (strcmp(temp->file, fname) == 0)   // Compare filenames
        {
            return FAILURE;   // duplicate found
        }
        if (temp->llink == NULL)   // If last node reached
            break;
        temp = temp->llink;   // Move to next node
    }

    // insert at end
    Slist *new = malloc(sizeof(Slist));   // Create new node
    strcpy(new->file, fname);   // Copy filename
    new->llink = NULL;    // Last node next = NULL
    temp->llink = new;  // Attach new node at end

    return SUCCESS;   // Return success
}

Mnode *create_Mainnode(char *word, char *fname)
{
    Mnode *new = malloc(sizeof(Mnode));   // Allocate main node
    if(!new)                              // Check allocation failure
        return NULL;

    strcpy(new->word, word);  // Copy word into main node
    new->filecount = 1;    // Initialize file count
    new->mlink = NULL;  // Next main node = NULL

    Snode *snew = create_Subnode(fname);  // Create subnode for file
    new->slink = snew;  // Attach subnode to main node

    return new;   // Return created main node
}

Snode *create_Subnode(char *fname)
{
    Snode *new_node = malloc(sizeof(Snode));   // Allocate subnode
    if(!new_node)      // Check allocation
        return NULL;

    new_node->wordcount = 1;   // Initialize word count
    strcpy(new_node->fname, fname);  // Copy filename
    new_node->slink = NULL;  // Next subnode = NULL
    return new_node;  // Return new subnode
}

void clear_input_buffer()
{
    int c;    // Variable to store character
    while ((c = getchar()) != '\n' && c != EOF);   // Clear until newline/EOF
}
