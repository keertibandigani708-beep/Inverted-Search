#include "main.h"   

int display_database(Mnode *arr[])
{
    printf("\n%-10s %-15s %-12s %-15s %-12s\n", "Index", "Word", "File count", "File name", "Word count");
    // Print table header with aligned columns

    printf("---------------------------------------------------------------\n");
    // Print separator line

    for (int index = 0; index < 27; index++)
    // Loop through all 27 hash table indexes
    {
        Mnode *mtemp = arr[index];
        // Pointer to main node at current index

        while (mtemp)
        // Traverse all main nodes in this chain
        {
            Snode *stemp = mtemp->slink;
            // Pointer to the first subnode of current main node

            // print first line (main node + first subnode)
            if (stemp)
            // If subnodes exist
            {
                printf("%-10d %-15s %-12d %-15s %-12d\n",
                       index, mtemp->word, mtemp->filecount, stemp->fname, stemp->wordcount);
                // Print main node and first subnode details

                stemp = stemp->slink;
                // Move to next subnode
            }
            else
            {
                // no subnodes, just print empty file row
                printf("%-10d %-15s %-12d %-15s %-12s\n", index, mtemp->word, mtemp->filecount, "-", "-");
                // Print main node with "-" values when no subnodes
            }

            // print remaining subnodes in aligned columns
            while (stemp)  // Print the remaining subnodes
            {
                // Print only subnode details (columns for main node remain empty)
                printf("%-10s %-15s %-12s %-15s %-12d\n",  "", "", "", stemp->fname, stemp->wordcount); 

                stemp = stemp->slink;   // Move to next subnode
            }

            mtemp = mtemp->mlink;  // Move to next main node in the current index
        }
    }

    return SUCCESS;
}
