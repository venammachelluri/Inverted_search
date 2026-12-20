#include "invertedsearch.h"

// updating database from backup file
int update_database(hash_t *hashtable)
{
    FILE *fp = fopen("backup.txt", "r");

    if(fp == NULL)
    {
        printf(RED "Backup file not found\n" RESET);
        return FAILURE;
    }

    char line[512];
    char word[100];
    char filename[256];

    int index;
    int file_count;
    int word_count;
    int records = 0;

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        if(sscanf(line, "#%d;%99[^;];%d;%255[^;];%d#",
                  &index, word, &file_count, filename, &word_count) != 5)
        {
            printf(RED "Invalid backup file format\n" RESET);
            fclose(fp);
            return FAILURE;
        }

        // checking backup values
        int calculated_index;

        if(isalpha((unsigned char)word[0]))
            calculated_index = tolower((unsigned char)word[0]) - 'a';
        else
            calculated_index = 26;

        if(index != calculated_index || file_count < 1 || word_count < 1)
        {
            printf(RED "Invalid backup data\n" RESET);
            fclose(fp);
            return FAILURE;
        }

        // inserting word according to its word count
        for(int i = 0; i < word_count; i++)
        {
            if(insert_word(hashtable, word, filename) == FAILURE)
            {
                fclose(fp);
                return FAILURE;
            }
        }

        records++;
    }

    fclose(fp);

    if(records == 0)
    {
        printf(RED "Backup file is empty\n" RESET);
        return FAILURE;
    }

    printf(GREEN "Database updated successfully\n" RESET);

    return SUCCESS;
}
