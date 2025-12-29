/* Name : KEERTI
   Date : 25/11/2025
   Description : Inverted Search */

#include "main.h"                       

int main(int argc, char *argv[])
{
    Slist *head = NULL;                // Pointer to store file list
    Mnode *arr[27] = {NULL};           // Array of main nodes (A–Z + others)

    // Validate input files
    if ((read_and_validate(argv, argc, &head)) == FAILURE)
    {
        printf("Please pass atleast one file\n");   // Error message
        return 0;                                   // Exit program
    }

    int option;                       // User choice for menu
    int db_created = 0;               // Flag: database created or not
    int db_updated = 0;               // Flag: database updated or not

    while (1)                          
    {
        // Display menu options
        printf("\n1. create database\n2. Display database\n3. Search database\n4. Save database\n5. Update database\n6. Exit\n");
        printf("Enter the choice: ");  
        scanf("%d", &option);    // Read user input

        switch (option)               
        {
            case 1:                   // Create database option
                if (db_created == 1)  // Check if already created
                {
                    printf("ERROR: Database already created. Cannot create again!\n");
                    break;
                }

                if (db_updated == 1)  // Check if updated earlier
                {
                    printf("ERROR: Database already updated. Create database again is not allowed!\n");
                    break;
                }

                // Call create database function
                if (create_database(&head, arr) == SUCCESS)
                {
                    printf("Database Created Successfully\n");  
                    db_created = 1;   // Mark created
                }
                else
                {
                    printf("Database is not created\n");
                }
                break;

            case 2:                   // Display database option
                if (db_created == 0)  // Check database availability
                {
                    printf("ERROR: Database not created. Display not possible.\n");
                    break;
                }
                display_database(arr);  // Display database contents
                break;

            case 3:                   // Search database option
                if (db_created == 0)
                {
                    printf("ERROR: Database not created. Search not possible.\n");
                    break;
                }
                search_database(arr); // Perform search
                break;

            case 4:                   // Save database to file
                if (db_created == 0)
                {
                    printf("ERROR: Database not created. Save not possible.\n");
                    break;
                }
                save_database(arr);  // Save database
                break;

            case 5:      // Update database option
                if (db_created == 0)
                {
                    printf("ERROR: Database not created. Update not possible.\n");
                    break;
                }

                if (db_updated == 1)  // Check if already updated
                {
                    printf("ERROR: Database already updated. Update not possible again!\n");
                    break;
                }

                update_database(arr);  // Update database
                db_updated = 1;    // Mark as updated
                break;

            case 6:    // Exit option
                printf("Exiting...\n");
                exit(0);   // Terminate program

            default:  // Invalid input case
                printf("Invalid choice. Try again.\n");
        }
    }
}
