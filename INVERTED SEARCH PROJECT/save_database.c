
#include "main.h"
int save_database(main_node *arr[])
{
    // Open the file "save.csv" in write mode
    FILE *file = fopen("save.csv", "w");
    if (file == NULL)
    {
        perror("Error opening file");
        return 0;
    }

    // Iterate through the entire array of main_node (one for each possible starting letter)
    
    for (int i = 0; i < 26; i++)
    {
        // If the array index is not NULL, there are words stored in this index
        if (arr[i] != NULL)
        {
            main_node *main_temp = arr[i]; // Start from the first main_node in this index

            // Traverse all main_node linked list for this index
            while (main_temp != NULL)
            {
                // Add starting delimiter
                // fprintf(file,"%c,", '#');
                fprintf(file,"#%d,",i);
                // Write the word and total file count
                fprintf(file, "%s,%d,", main_temp->word, main_temp->file_count);

                // Print the file details stored in the sub_node list
                sub_node *sub_temp = main_temp->main_link;
                while (sub_temp != NULL)
                {
                    fprintf(file, "%s,%d,", sub_temp->file_name, sub_temp->count);
                    sub_temp = sub_temp->sub_link;
                }

                // Add ending delimiter and newline
                fprintf(file,"%c\n", '#');
                // fprintf(file,"\n");

                // Move to the next word in the main_node linked list
                main_temp = main_temp->link;
            }
        }
    }
    // Close the file after writing
    fclose(file);
    return SUCCESS;
}
