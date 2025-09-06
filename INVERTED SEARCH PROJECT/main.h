#ifndef MAIN_H
#define MAIN_H

#define SUCCESS 0
#define FAILURE 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
// Define the structure for a singly linked list node
typedef struct Node {
    char name[50];      // To store the file name
    struct Node *link;  // Pointer to the next node
} Slist;

typedef struct SUB_NODE
{
    char file_name[50];
    int count;
    struct SUB_NODE *sub_link;
}sub_node;

typedef struct MAIN_NODE
{
    char word[50];
    int file_count;
    int index;
    struct MAIN_NODE *link;
    struct MAIN_NODE *sub_link;
    struct SUB_NODE *main_link;

}main_node;


// Function prototypes
int read_and_validate(int argc, char *argv[], Slist **head);
int insert_at_last(Slist **head, char *data);
void print_list(Slist *head);
int is_file_in_list(Slist *head, char *data);
int create_database(Slist **head, main_node *arr[]);
void display_database(main_node *arr[]);
int save_database(main_node *arr[]);
int search_database(main_node *arr[]);
int update_database(main_node *arr[], char *file, Slist **D_head);


#endif // MAIN_H
