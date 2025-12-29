#include "main.h"

int create_database(Slist **head, Mnode *arr[])
{
    Slist *ftemp = *head;    // Pointer to traverse file list

    while (ftemp) // Loop through each file in Slist
    {
        char word[20];                        // Buffer to store each scanned word
        FILE *fptr = fopen(ftemp->file, "r"); // Open current file in read mode
        if (!fptr)                            // Check if file could not be opened
        {
            printf("Cannot open %s\n", ftemp->file);   // Print error
            return FAILURE;              
        }

        while (fscanf(fptr, "%s", word) == 1) // Read word by word from the file
        {
            int index = tolower(word[0]) - 'a';  // Calculate index based on first character
            if (!(index >= 0 && index <= 25))    // If character is not alphabet
            {
                index = 26;  // Store in index 26 (special bucket)
            }

            if (arr[index] == NULL) // If no main node exists at index
            {
                Mnode *new = create_Mainnode(word, ftemp->file); // Create first main node
                if (new == NULL)                 // If memory allocation failed
                {
                    fclose(fptr);   // Close file
                    return FAILURE;               
                }
                arr[index] = new;  // Insert new main node at index
                continue;      // Continue to next word
            }

            /* main node exists – search */
            Mnode *mtemp = arr[index], *mprev = NULL; // Traverse main nodes

            while (mtemp)  // Loop through main node chain
            {
                /* word found */
                if (strcmp(mtemp->word, word) == 0) // If same word found
                {
                    Snode *stemp = mtemp->slink; // Traverse subnode list
                    Snode *sprev = NULL;

                    while (stemp)    // Loop through sub nodes
                    {
                        /* file exists → increase count */
                        if (strcmp(stemp->fname, ftemp->file) == 0)  // File already present
                        {
                            stemp->wordcount++;     // Increase word count
                            goto next_word;         // Go to next word
                        }
                        sprev = stemp;   // Move prev pointer
                        stemp = stemp->slink;       // Move to next subnode
                    }

                    /* file NOT found → new subnode */
                    Snode *sn = create_Subnode(ftemp->file); // Create new subnode
                    sprev->slink = sn;   // Link new subnode at end
                    mtemp->filecount++;  // Increase file count
                    goto next_word;      // Continue with next word
                }

                mprev = mtemp;   // Move prev pointer
                mtemp = mtemp->mlink;  // Move to next main node
            }

            /* word not found → add new mainnode */
            Mnode *mnew = create_Mainnode(word, ftemp->file); // Create new main node
            mprev->mlink = mnew;                    // Attach new node at the end

        next_word:
            continue; // Continue file scanning
        }

        fclose(fptr);  // Close file after processing
        ftemp = ftemp->llink;  // Move to next file in list
    }

    return SUCCESS;                                   
}
