#include "main.h"

int search_database(main_node *arr[])
{
    char Word[100]; // Use an array to store the word
    printf("Enter the word to be searched:\n");
    if (scanf("%99s", Word) != 1) {
        printf("Invalid input\n");
        return FAILURE;
    }

    // Iterate through the entire array of main_node (one for each possible starting letter)
    for (int i = 0; i < 26; i++)
    {
        // If the array index is not NULL, there are words stored in this index
        if (arr[i] != NULL)
        {
            main_node *main_temp = arr[i]; // Start from the first main_node in this index

            // Traverse the main_node linked list for this index
            while (main_temp != NULL)
            {
                if (strcmp(Word, main_temp->word) == 0)
                { // Check if the word matches
                    printf("Total Files: %d\n", main_temp->file_count);

                    // Traverse and print the file details stored in the sub_node list
                    sub_node *sub_temp = main_temp->main_link;
                    while (sub_temp != NULL)
                    {
                        printf("  File name: %s, Count: %d\n", sub_temp->file_name, sub_temp->count);
                        sub_temp = sub_temp->sub_link;
                    }

                    return SUCCESS; // Exit the function immediately after printing
                }

                main_temp = main_temp->link; // Move to the next word in the linked list
            }
        }
    }
    printf("INFO: Data not found!\n");
    return FAILURE;
}
