#include "main.h"

void display_database(main_node *arr[]) {
    // Iterate through the entire array of main_node (one for each possible starting letter)
    for (int i = 0; i < 26; i++) {
        // If the array index is not NULL, there are words stored in this index
        if (arr[i] != NULL) {
            main_node *main_temp = arr[i]; // Start from the first main_node in this index

            // Traverse all main_node linked list for this index
            while (main_temp != NULL) {
                printf("[%2d]  ", i);                          // Print index with 2-digit width
                printf("%-20s", main_temp->word);             // Left-align word, fixed width 20
                printf("%3d File/s   ", main_temp->file_count); // Right-align file count, fixed width 3

                // Print the file details stored in the sub_node list
                sub_node *sub_temp = main_temp->main_link;
                while (sub_temp != NULL) {
                    printf("%-15s %-3d", sub_temp->file_name, sub_temp->count); // Left-align file name and count
                    sub_temp = sub_temp->sub_link;
                }

                // Move to the next word in the main_node linked list
                main_temp = main_temp->link;
                printf("\n"); // Add a blank line between words
            }
        }
    }
}
