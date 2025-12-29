#include "main.h"

int update_database(Mnode *arr[])   // Function to update word count for a specific file
{
    char fname[20], word[20];   // Buffers to store file name and word
    int newcount;               // Variable to store new word count

    printf("Enter the word to update: ");   // Ask user for the word
    scanf("%s", word);    // Read the word
    clear_input_buffer();  // Clear leftover input

    // Check valid alphabet
    if (!isalpha(word[0]))    // If first character is not a letter
    {
        printf("Invalid word. Enter alphabets only.\n");  // Print error
        return 0;                                          // Exit function
    }

    printf("Enter the file name to update: "); // Ask user for file name
    scanf("%s", fname);   // Read file name
    clear_input_buffer();        // Clear buffer

    int index = tolower(word[0]) % 97;   // Convert first char to index (a=0, b=1...)
    Mnode *temp = arr[index];    // Move to corresponding main node list

    while (temp)                         // Traverse main nodes
    {
        if (strcmp(temp->word, word) == 0)   // Check if word matches
        {
            Snode *sub = temp->slink;        // Pointer to subnode list
            while (sub)                      // Traverse subnodes
            {
                if (strcmp(sub->fname, fname) == 0)   // Check if filename matches
                {
                    printf("Enter new word count: ");  // Ask for new count

                    if (scanf("%d", &newcount) != 1)   // Validate integer input
                    {
                        printf("Invalid input. Enter numbers only.\n"); // Error
                        clear_input_buffer();             // Clear buffer
                        return 0;                        // Exit
                    }
                    clear_input_buffer();                // Clear buffer

                    sub->wordcount = newcount;           // Update word count
                    printf("Updated successfully.\n");   // Print success
                    return 1;                            // Return success
                }
                sub = sub->slink;        // Move to next subnode
            }

            printf("File not present for this word.\n"); // File not found under word
            return 0;                                    // Exit
        }

        temp = temp->mlink;  // Move to next main node
    }

    printf("Word not present in database.\n");   // Word not found
    return 0;                                      
}
