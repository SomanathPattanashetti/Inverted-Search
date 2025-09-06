#include "main.h"
int flag = 0;

int main(int argc, char *argv[])
{
    int update_flag = 1, create_flag = 1;
    Slist *head = NULL;       // Initialize head of the linked list
    main_node *arr[27] = {0}; // Initialize main_node array
    if (argc > 1)
    {
        if (read_and_validate(argc, argv, &head) == SUCCESS)
        {
            printf("INFO:Read and validation done successfuly\n");
        }
    }
    else
    {
        printf("INFO : Insufficient Arguments\n");
        return 0;
    }
    int choice; // User's choice
    char ch;
    
   

    do
    { // Infinite loop for menu
        // Display menu
        printf("\nMenu:\n");
        printf("1. Create Database\n");
        printf("2. Search Database\n");
        printf("3. Display Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear input buffer
            choice = -1; // Invalid choice
        }

        switch (choice)
        {
        case 1:
            // Call create_database function
            if (create_flag)
            {
                if (create_database(&head, arr) == SUCCESS)
                {
                    create_flag = 0;
                    printf("Database created successfully.\n");
                }
                else
                {
                    printf("Failed to create database.\n");
                }
            }
            else
            {
                printf("Create database is not possible Info : already data base is created\n");
            }
            break;
        case 2:
            // call search_database function
            if (search_database(arr) == FAILURE)
            {
                printf("INFO:Data not found!\n");
            }
            break;
        case 3:
            // Call display_database function
            if (flag == 0)
            {
                printf("INFO:Database is Empty!\n");
            }
            else
            {
                display_database(arr);
            }
            break;
        case 4:
            if (save_database(arr) == SUCCESS)
            {
                printf("INFO:Data saved to save.csv successfully.\n");
            }
            else
            {
                printf("INFO:Data saving to save.csv FAILED!.\n");
            }
            break;
        case 5:
        {
            if (update_flag)
            {
                printf("update function calling:\n");
                char file[100];
                printf("Enter the file name:\n");
                if (scanf("%99s", file) != 1) {
                    printf("Invalid input\n");
                    break;
                }
                if (strstr(file, ".csv") != NULL)
                {
                    update_flag = 0;
                    printf("updata callig\n");
                    update_database(arr, file, &head);
                }
            }
            else
            {
                printf("Update database is not possible INFO : Already data base is Updated\n");
            }
            break;
        }

        case 6:
            // Exit the program
            printf("Exiting...\n");
            return 0;

        default:
            printf("Invalid choice. Please try again.\n");
        }
        printf("Do you want to continue Y/y\n");
        if (scanf(" %c", &ch) != 1) {
            ch = 'n';
        }
    } while (ch == 'Y' || ch == 'y');

    // return 0;
}

int read_and_validate(int argc, char *argv[], Slist **head)
{
    for (int i = 1; i < argc; i++) // Start at 1 to skip program name
    {
        char *ext = strstr(argv[i], ".");
        if (ext && !strcmp(ext, ".txt"))
        { // Check if the argument contains ".txt"
            printf("INFO: %s has a .txt extension\n", argv[i]);

            // Check file availability
            FILE *file = fopen(argv[i], "r");
            if (file)
            {
                printf("INFO: %s is available and can be opened.\n", argv[i]);

                // Check whether file contains data
                if (fgetc(file) == EOF)
                {
                    printf("INFO: The file is empty.\n");
                }
                else
                {
                    rewind(file); // Reset file pointer for future use

                    // Check for duplicates before adding to the list
                    if (is_file_in_list(*head, argv[i]))
                    {
                        printf("INFO: %s is already added to the list.\n", argv[i]);
                    }
                    else
                    {
                        insert_at_last(head, argv[i]);
                        printf("INFO: %s is added to the list.\n", argv[i]);
                    }
                }

                fclose(file); // Close the file
            }
            else
            {
                printf("ERROR: %s does not exist.\n", argv[i]);
            }
        }
        else
        {
            printf("INFO: %s does not have a .txt extension.\n", argv[i]);
        }
    }

    return SUCCESS;
}

int insert_at_last(Slist **head, char *data)
{
    // Create a new node
    Slist *new_node = malloc(sizeof(Slist));
    if (new_node == NULL)
    {
        return FAILURE;
    }

    strncpy(new_node->name, data, sizeof(new_node->name) - 1);
    new_node->name[sizeof(new_node->name) - 1] = '\0'; // Copy file name into the node
    new_node->link = NULL;

    // Add the new node at the end of the list
    if (*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }

    Slist *temp = *head;
    while (temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = new_node;

    return SUCCESS;
}

void print_list(Slist *head)
{
    printf("Files in list:\n");
    if (head == NULL)
    {
        printf("INFO: List is empty\n");
    }
    else
    {
        while (head)
        {
            printf("%s -> ", head->name);
            head = head->link;
        }
        printf("NULL\n");
    }
}

int is_file_in_list(Slist *head, char *data)
{
    while (head != NULL)
    {
        if (strcmp(head->name, data) == 0)
        {             // Compare file names
            return 1; // File found
        }
        head = head->link; // Move to the next node
    }
    return 0; // File not found
}
