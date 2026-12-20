
#include "invertedsearch.h"

// searching word in database
int search_database(hash_t *hashtable, char *word)
{
    // converting word into lowercase
    for(int i = 0; word[i] != '\0'; i++)
    {
        word[i] = tolower((unsigned char)word[i]);
    }

    // calculating hash index
    int index;

    if(isalpha((unsigned char)word[0]))
        index = word[0] - 'a';
    else
        index = 26;

    // searching word in main node
    main_node *temp = hashtable[index].link;

    while(temp != NULL)
    {
        if(strcmp(temp->word, word) == 0)
        {
            printf("\n");
            printf(PURPLE "\t\t\tSEARCH RESULT\n" RESET);

            printf(YELLOW);
            printf("+-------+-----------------+------------+-----------------+------------+\n");
            printf(RESET);

            printf(PURPLE);
            printf("| Index | Word            | Filecount  | Filename        | Wordcount  |\n");
            printf(RESET);

            printf(YELLOW);
            printf("+-------+-----------------+------------+-----------------+------------+\n");
            printf(RESET);

            sub_node *sub_temp = temp->sub_link;

            int first = 1;

            while(sub_temp != NULL)
            {
                printf(YELLOW "| " RESET);

                if(first)
                {
                    printf(CYAN "%-5d" RESET, index);

                    printf(YELLOW " | " RESET);
                    printf(CYAN "%-15s" RESET, temp->word);

                    printf(YELLOW " | " RESET);
                    printf(CYAN "%-10d" RESET, temp->file_count);

                    first = 0;
                }
                else
                {
                    printf("%-5s", "");
                    printf(YELLOW " | " RESET);

                    printf("%-15s", "");
                    printf(YELLOW " | " RESET);

                    printf("%-10s", "");
                }

                printf(YELLOW " | " RESET);
                printf(CYAN "%-15s" RESET, sub_temp->file_name);

                printf(YELLOW " | " RESET);
                printf(CYAN "%-10d" RESET, sub_temp->word_count);

                printf(YELLOW " |\n" RESET);

                sub_temp = sub_temp->link;
            }

            printf(YELLOW);
            printf("+-------+-----------------+------------+-----------------+------------+\n");
            printf(RESET);

            return SUCCESS;
        }

        temp = temp->main_link;
    }

    printf(RED "\nWord '%s' not found in database\n" RESET, word);

    return FAILURE;
}
