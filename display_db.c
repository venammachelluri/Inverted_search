#include "invertedsearch.h"

// displaying database
void display_database(hash_t *hashtable)
{
    int flag = 0;

    printf("\n");
    printf(PURPLE "\t\t\tINVERTED SEARCH DATABASE\n" RESET);

    printf(YELLOW);
    printf("+-------+-----------------+------------+-----------------+------------+\n");
    printf(RESET);

    printf(PURPLE);
    printf("| Index | Word            | Filecount  | Filename        | Wordcount  |\n");
    printf(RESET);

    printf(YELLOW);
    printf("+-------+-----------------+------------+-----------------+------------+\n");
    printf(RESET);

    for(int i = 0; i < 27; i++)
    {
        main_node *temp = hashtable[i].link;

        while(temp != NULL)
        {
            flag = 1;

            sub_node *sub_temp = temp->sub_link;

            int first = 1;

            while(sub_temp != NULL)
            {
                printf(YELLOW "| " RESET);

                if(first)
                {
                    printf(CYAN "%-5d" RESET, i);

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

            temp = temp->main_link;
        }
    }

    if(flag == 0)
    {
        printf(RED "Database is empty\n" RESET);
    }
}
