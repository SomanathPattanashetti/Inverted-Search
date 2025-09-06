#include "main.h"
extern int flag;
int create_database(Slist **head, main_node *arr[])
{
    flag = 1;
    FILE *file;
    Slist *temp_fname = *head;
    char firstword[50];
    int idx;

    while (temp_fname != NULL)
    {
        // Open the file
        file = fopen(temp_fname->name, "r");
        if (file == NULL)
        {
            printf("ERROR: Could not open file %s.\n", temp_fname->name);
            temp_fname = temp_fname->link; // Move to the next file
            continue;
        }

        // Check if the file is empty
        if (fgetc(file) == EOF)
        {
            printf("INFO: The file %s is empty.\n", temp_fname->name);
            fclose(file);
            temp_fname = temp_fname->link; // Move to the next file
            continue;
        }

        // Reset file pointer to the start
        rewind(file);

        while (fscanf(file, "%s", firstword) == 1)
        {
            // Calculate index
            if (isupper(firstword[0]))
                idx = firstword[0] - 'A';
            else if (islower(firstword[0]))
                idx = firstword[0] - 'a';

            // If arr[idx] is NULL, create a new main_node and sub_node
            if (arr[idx] == NULL)
            {
                main_node *new_main = malloc(sizeof(main_node));
                sub_node *new_sub = malloc(sizeof(sub_node));
                if (new_main == NULL || new_sub == NULL)
                {
                    printf("ERROR: Memory allocation failed.\n");
                    fclose(file);
                    return FAILURE;
                }

                strncpy(new_main->word, firstword, sizeof(new_main->word) - 1);
                new_main->word[sizeof(new_main->word) - 1] = '\0';
                new_main->file_count = 1; // First file for the word
                new_main->index = idx;
                new_main->link = NULL;
                new_main->main_link = new_sub;

                strncpy(new_sub->file_name, temp_fname->name, sizeof(new_sub->file_name) - 1);
                new_sub->file_name[sizeof(new_sub->file_name) - 1] = '\0';
                new_sub->count = 1;
                new_sub->sub_link = NULL;

                arr[idx] = new_main;
            }
            else
            {
                // Traverse the main_node list
                main_node *main_temp = arr[idx];
                while (main_temp != NULL)
                {
                    if (strcmp(main_temp->word, firstword) == 0)
                    {
                        // Word exists, check sub_node
                        sub_node *sub_temp = main_temp->main_link;
                        int file_found = 0; // Track if the file already exists

                        while (sub_temp != NULL)
                        {
                            if (strcmp(sub_temp->file_name, temp_fname->name) == 0)
                            {
                                // File exists, increment count
                                sub_temp->count++;
                                file_found = 1;
                                break;
                            }
                            sub_temp = sub_temp->sub_link;
                        }

                        if (file_found == 0)
                        {
                            // File does not exist, add new sub_node
                            sub_node *new_sub = malloc(sizeof(sub_node));
                            if (new_sub == NULL)
                            {
                                printf("ERROR: Memory allocation failed.\n");
                                fclose(file);
                                return FAILURE;
                            }
                            strncpy(new_sub->file_name, temp_fname->name, sizeof(new_sub->file_name) - 1);
                            new_sub->file_name[sizeof(new_sub->file_name) - 1] = '\0';
                            new_sub->count = 1;
                            new_sub->sub_link = main_temp->main_link;
                            main_temp->main_link = new_sub;

                            // Increment file_count since this is a new file
                            main_temp->file_count++;
                        }
                        break;
                    }

                    // If no matching word found, move to next main_node
                    if (main_temp->link == NULL)
                    {
                        main_node *new_main = malloc(sizeof(main_node));
                        sub_node *new_sub = malloc(sizeof(sub_node));
                        if (new_main == NULL || new_sub == NULL)
                        {
                            printf("ERROR: Memory allocation failed.\n");
                            fclose(file);
                            return FAILURE;
                        }

                        strncpy(new_main->word, firstword, sizeof(new_main->word) - 1);
                        new_main->word[sizeof(new_main->word) - 1] = '\0';
                        new_main->file_count = 1; // First file for the word
                        new_main->index = idx;
                        new_main->link = NULL;
                        new_main->main_link = new_sub;

                        strncpy(new_sub->file_name, temp_fname->name, sizeof(new_sub->file_name) - 1);
                        new_sub->file_name[sizeof(new_sub->file_name) - 1] = '\0';
                        new_sub->count = 1;
                        new_sub->sub_link = NULL;

                        main_temp->link = new_main;
                        break;
                    }
                    main_temp = main_temp->link;
                }
            }
        }

        // Close the file and move to the next file
        fclose(file);
        temp_fname = temp_fname->link;
    }
    return 0;
}
