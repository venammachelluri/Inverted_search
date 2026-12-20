#include "invertedsearch.h"

// creating database
int create_database(Slist *head, hash_t *hashtable)
{
    while(head != NULL)
    {
        FILE *fp = fopen(head->file_name, "r");

        if(fp == NULL)
            return FAILURE;

        char word[100];

        while(fscanf(fp, "%99s", word) != EOF)
        {
            // converting word into lowercase
            for(int i = 0; word[i] != '\0'; i++)
            {
                word[i] = tolower((unsigned char)word[i]);
            }


            // inserting word into database
            if(insert_word(hashtable, word, head->file_name) == FAILURE)
            {
                fclose(fp);
                return FAILURE;
            }
        }

        fclose(fp);
        head = head->link;
    }

    return SUCCESS;
}


// inserting word into database
int insert_word(hash_t *hashtable, char *word, char *filename)
{
    int index;

    if(isalpha((unsigned char)word[0]))
        index = word[0] - 'a';
    else
        index = 26;

    main_node *temp = hashtable[index].link;

    // checking whether word is already present
    while(temp != NULL)
    {
        if(strcmp(temp->word, word) == 0)
        {
            sub_node *sub_temp = temp->sub_link;

            // checking whether filename is already present
            while(sub_temp != NULL)
            {
                if(strcmp(sub_temp->file_name, filename) == 0)
                {
                    sub_temp->word_count++;
                    return SUCCESS;
                }

                sub_temp = sub_temp->link;
            }

            // creating new sub node
            sub_node *new_sub = malloc(sizeof(sub_node));

            if(new_sub == NULL)
                return FAILURE;

            new_sub->file_name = malloc(strlen(filename) + 1);

            if(new_sub->file_name == NULL)
            {
                free(new_sub);
                return FAILURE;
            }

            strcpy(new_sub->file_name, filename);
            new_sub->word_count = 1;
            new_sub->link = NULL;

            sub_temp = temp->sub_link;

            while(sub_temp->link != NULL)
                sub_temp = sub_temp->link;

            sub_temp->link = new_sub;

            temp->file_count++;

            return SUCCESS;
        }

        temp = temp->main_link;
    }

    // creating new main node
    main_node *new_main = malloc(sizeof(main_node));

    if(new_main == NULL)
        return FAILURE;

    new_main->word = malloc(strlen(word) + 1);

    if(new_main->word == NULL)
    {
        free(new_main);
        return FAILURE;
    }

    strcpy(new_main->word, word);

    // creating first sub node
    sub_node *new_sub = malloc(sizeof(sub_node));

    if(new_sub == NULL)
    {
        free(new_main->word);
        free(new_main);
        return FAILURE;
    }

    new_sub->file_name = malloc(strlen(filename) + 1);

    if(new_sub->file_name == NULL)
    {
        free(new_sub);
        free(new_main->word);
        free(new_main);
        return FAILURE;
    }

    strcpy(new_sub->file_name, filename);

    new_sub->word_count = 1;
    new_sub->link = NULL;

    new_main->file_count = 1;
    new_main->sub_link = new_sub;
    new_main->main_link = NULL;

    // inserting main node into hash table
    if(hashtable[index].link == NULL)
    {
        hashtable[index].link = new_main;
    }
    else
    {
        temp = hashtable[index].link;

        while(temp->main_link != NULL)
            temp = temp->main_link;

        temp->main_link = new_main;
    }

    return SUCCESS;
}

