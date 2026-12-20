#include "invertedsearch.h"

// saving database into backup file
int save_database(hash_t *hashtable)
{
    FILE *fp = fopen("backup.txt", "w");

    if(fp == NULL)
    {
        printf(RED "Unable to create backup file\n" RESET);
        return FAILURE;
    }

    //fprintf(fp, "#INVERTED_SEARCH_DATABASE#\n");

    for(int i = 0; i < 27; i++)
    {
        main_node *temp = hashtable[i].link;

        while(temp != NULL)
        {
            sub_node *sub_temp = temp->sub_link;

            while(sub_temp != NULL)
            {
                fprintf(fp, "#%d;%s;%d;%s;%d#\n",
                        i,
                        temp->word,
                        temp->file_count,
                        sub_temp->file_name,
                        sub_temp->word_count);

                sub_temp = sub_temp->link;
            }

            temp = temp->main_link;
        }
    }

    fclose(fp);

    printf(GREEN "Database saved successfully in backup.txt\n" RESET);

    return SUCCESS;
}
