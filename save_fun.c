#include "main.h"                   

int save_database(Mnode *arr[])
{
    FILE *fp = fopen("backup.txt", "w");      // Open backup file in write mode
    if (fp == NULL)                           // Check if file failed to open
    {
        printf("Unable to open file\n");      // Print error message
        return FAILURE;                       // Return failure status
    }

    // Loop through all hash table indices (0–26)
    for (int i = 0; i < 27; i++)
    {
        Mnode *temp = arr[i];   // Pointer to main node at current index

        while (temp != NULL)   // Traverse all main nodes in the chain
        {
            // Write index, word and file count to file
            fprintf(fp, "#%d;%s;%d;", i, temp->word, temp->filecount);

            Snode *st = temp->slink; // Pointer to first subnode (file list)

            while (st != NULL)    // Traverse through all subnodes
            {
                // Write file name and word count
                fprintf(fp, "%s;%d;", st->fname, st->wordcount);
                st = st->slink;               // Move to next subnode
            }

            fprintf(fp, "#\n");    // Write end marker for this word block
            temp = temp->mlink;  // Move to next main node in the chain
        }
    }

    fclose(fp);      // Close file after writing
    printf("Database saved successfully to backup.txt\n");   // Success message
    return SUCCESS;                            
}
