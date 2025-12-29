#include "main.h"   

int search_database(Mnode *arr[])
{
    char word[20];            // Array to store the word to search
    printf("Enter the word to search : ");
    scanf("%s", word);        // Read the word from user

    int index = tolower(word[0]) - 'a';  // Calculate hash index from first letter

    if (index < 0 || index >= 26)        // Validate index range (only a–z allowed)
    {
        printf("Invalid word\n");       // Print error for invalid starting character
        return FAILURE;                 // Return failure status
    }

    Mnode *temp = arr[index];   // Point to the main node list at this index

    while (temp != NULL)    // Traverse main node list
    {
        if (strcmp(temp->word, word) == 0)   // Check if word matches current main node
        {
            printf("The Word is found\n");   // Word found message

            printf("The word \"%s\" is present in %d files:\n",
                   temp->word, temp->filecount);  // Print word and file count

            Snode *ftemp = temp->slink;  // Pointer to first subnode (file list)

            while (ftemp != NULL)  // Traverse subnode list
            {
                printf("%s\n", ftemp->fname);   // Print file name containing the word
                ftemp = ftemp->slink;           // Move to next subnode
            }

            printf("\n");  // Print newline for spacing
            return SUCCESS;  // Word found, return success
        }
        temp = temp->mlink;    // Move to next main node
    }

    printf("The Word is not found\n");  // Word not found after full traversal
    return FAILURE;                              
}
