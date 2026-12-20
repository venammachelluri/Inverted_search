#include "invertedsearch.h"

// validating command line arguments
int read_and_validate_args(int argc, char *argv[], Slist **head)
{
    if(argc < 2)
        return FAILURE;

    for(int i = 1; i < argc; i++)
    {
        if(check_file_extension(argv[i]) == FAILURE)
            continue;

        if(check_file_exist(argv[i]) == FAILURE)
            continue;

        if(check_file_empty(argv[i]) == FAILURE)
            continue;

        if(check_duplicate(*head, argv[i]) == FAILURE)
            continue;

        if(insert_at_last(head, argv[i]) == FAILURE)
            return FAILURE;
    }

    if(*head == NULL)
        return FAILURE;

    return SUCCESS;
}


// checking file extension
int check_file_extension(char *filename)
{
    char *ext = strrchr(filename, '.');

    if(ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("File %s does not have a .txt extension\n", filename);
        return FAILURE;
    }

    return SUCCESS;
}

// checking whether file exists
int check_file_exist(char *filename)
{
    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("File %s does not exist\n", filename);
        return FAILURE;
    }

    fclose(fp);
    return SUCCESS;
}

// checking whether file is empty
int check_file_empty(char *filename)
{
    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
        return FAILURE;

    int ch;

    while((ch = fgetc(fp)) != EOF)
    {
        if(!isspace(ch))
        {
            fclose(fp);
            return SUCCESS;
        }
    }

    fclose(fp);
    printf("File %s is empty\n", filename);
    return FAILURE;
}


// checking duplicate filename
int check_duplicate(Slist *head, char *filename)
{
    while(head != NULL)
    {
        if(strcmp(head->file_name, filename) == 0)
        {
            printf("File %s is a duplicate\n", filename);
            return FAILURE;
        }

        head = head->link;
    }

    return SUCCESS;
}

// inserting filename into slist
int insert_at_last(Slist **head, char *filename)
{
    Slist *new = malloc(sizeof(Slist));

    if(new == NULL)
        return FAILURE;

    new->file_name = malloc(strlen(filename) + 1);

    if(new->file_name == NULL)
    {
        free(new);
        return FAILURE;
    }

    strcpy(new->file_name, filename);
    new->link = NULL;

    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Slist *temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new;

    return SUCCESS;
}

//check backup file present or not

// checking whether entered file is backup file
int check_backup_file(char *filename)
{
    char *name = strrchr(filename, '/');

    if(name == NULL)
        name = filename;
    else
        name++;

    if(strcmp(name, "backup.txt") == 0)
    {
        printf("Backup file cannot be given as input\n");
        return FAILURE;
    }

    return SUCCESS;
}