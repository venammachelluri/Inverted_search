#ifndef INVERTEDSEARCH_H
#define INVERTEDSEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// structure to store filenames
typedef struct node
{
    char *file_name;
    struct node *link;
} Slist;

// forward declarations
typedef struct main_node main_node;
typedef struct sub_node sub_node;

// structure to store file details and word count
struct sub_node
{
    int word_count;
    char *file_name;
    sub_node *link;
};

// structure to store unique words
struct main_node
{
    int file_count;
    char *word;
    sub_node *sub_link;
    main_node *main_link;
};

// structure for hash table
typedef struct hash
{
    int index;
    main_node *link;
} hash_t;

// defining constants
#define SUCCESS 0
#define FAILURE -1

//colours
#define PURPLE  "\033[1;35m"
#define CYAN    "\033[1;36m"
#define YELLOW  "\033[1;33m"
#define GREEN   "\033[1;32m"
#define RED     "\033[1;31m"
#define WHITE   "\033[1;37m"
#define RESET   "\033[0m"


// function declarations
//validation functions
int check_file_extension(char *filename);
int check_file_exist(char *filename);
int check_file_empty(char *filename);
int check_duplicate(Slist *head, char *filename);
int insert_at_last(Slist **head, char *filename);
int read_and_validate_args(int argc, char *argv[], Slist **head);
int check_backup_file(char *filename);
//create db
int create_database(Slist *head, hash_t *hashtable);
int insert_word(hash_t *hashtable, char *word, char *filename);
//display db
void display_database(hash_t *hashtable);
//search db
int search_database(hash_t *hashtable, char *word);
//save db
int save_database(hash_t *hashtable);
//update db
int update_database(hash_t *hashtable);
#endif
