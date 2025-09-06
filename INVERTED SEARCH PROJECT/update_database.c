#include "main.h"

int update_database(main_node *arr[], char *file, Slist **D_head)
{
    FILE *fptr = fopen(file, "r");
    if (!fptr) {
        printf("ERROR: File <%s> Doesn't Exist\n", file);
        return FAILURE;
    }

    fseek(fptr, 0, SEEK_END);
    if (!ftell(fptr)) {
        printf("ERROR: File <%s> is EMPTY\n", file);
        fclose(fptr);
        return FAILURE;
    }
    fseek(fptr, 0, SEEK_SET);

    char line[1024];
    while (fgets(line, sizeof(line), fptr)) {
        if (line[0] == '#') {
            char *token = strtok(line + 1, ",");
            int index = atoi(token);

            token = strtok(NULL, ",");
            char *word = token;

            token = strtok(NULL, ",");
            int file_count = atoi(token);

            main_node *current_main = arr[index];
            int word_found = 0;

            while (current_main) {
                if (strcmp(current_main->word, word) == 0) {
                    for (int i = 0; i < file_count; i++) {
                        char *file_name = strtok(NULL, ",");
                        int word_count = atoi(strtok(NULL, ","));

                        sub_node *current_sub = current_main->main_link;
                        sub_node *prev_sub = NULL;
                        int file_found = 0;

                        while (current_sub) {
                            if (strcmp(current_sub->file_name, file_name) == 0) {
                                current_sub->count += word_count;
                                file_found = 1;
                                break;
                            }
                            prev_sub = current_sub;
                            current_sub = current_sub->sub_link;
                        }

                        if (!file_found) {
                            sub_node *new_sub = malloc(sizeof(sub_node));
                            strncpy(new_sub->file_name, file_name, sizeof(new_sub->file_name) - 1);
                            new_sub->file_name[sizeof(new_sub->file_name) - 1] = '\0';
                            new_sub->count = word_count;
                            new_sub->sub_link = NULL;

                            if (prev_sub == NULL) {
                                current_main->main_link = new_sub;
                            } else {
                                prev_sub->sub_link = new_sub;
                            }

                            current_main->file_count++;
                        }
                    }
                    word_found = 1;
                    break;
                }
                current_main = current_main->link;
            }

            if (!word_found) {
                main_node *new_main = malloc(sizeof(main_node));
                strncpy(new_main->word, word, sizeof(new_main->word) - 1);
                new_main->word[sizeof(new_main->word) - 1] = '\0';
                new_main->file_count = 0;
                new_main->main_link = NULL;
                new_main->link = arr[index];
                arr[index] = new_main;

                for (int i = 0; i < file_count; i++) {
                    char *file_name = strtok(NULL, ",");
                    int word_count = atoi(strtok(NULL, ","));

                    sub_node *new_sub = malloc(sizeof(sub_node));
                    strncpy(new_sub->file_name, file_name, sizeof(new_sub->file_name) - 1);
                    new_sub->file_name[sizeof(new_sub->file_name) - 1] = '\0';
                    new_sub->count = word_count;
                    new_sub->sub_link = NULL;

                    if (new_main->main_link == NULL) {
                        new_main->main_link = new_sub;
                    } else {
                        sub_node *temp = new_main->main_link;
                        while (temp->sub_link) {
                            temp = temp->sub_link;
                        }
                        temp->sub_link = new_sub;
                    }

                    new_main->file_count++;
                }
            }
        } else {
            printf("ERROR: File format is incorrect\n");
            fclose(fptr);
            return FAILURE;
        }
    }

    printf("Update_database completed:\n");
    fclose(fptr);
    return SUCCESS;
}
