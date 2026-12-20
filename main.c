#include "invertedsearch.h"

// freeing the existing database
void free_database(hash_t *hashtable)
{
    for(int i = 0; i < 27; i++)
    {
        main_node *main_temp = hashtable[i].link;

        while(main_temp != NULL)
        {
            main_node *main_next = main_temp->main_link;

            sub_node *sub_temp = main_temp->sub_link;

            while(sub_temp != NULL)
            {
                sub_node *sub_next = sub_temp->link;

                free(sub_temp->file_name);
                free(sub_temp);

                sub_temp = sub_next;
            }

            free(main_temp->word);
            free(main_temp);

            main_temp = main_next;
        }

        hashtable[i].link = NULL;
    }
}

int main(int argc, char *argv[])
{
    Slist *head = NULL;
    Slist *temp;

    int choice;
    int files_loaded = 0;
    int database_ready = 0;
    int files_created = 0;

    char word[100];

    // initializing hash table
    hash_t hashtable[27];

    for(int i = 0; i < 27; i++)
    {
        hashtable[i].index = i;
        hashtable[i].link = NULL;
    }

    while(1)
    {
        printf("\n");
        printf(PURPLE "================================\n");
        printf("         INVERTED SEARCH\n");
        printf("================================\n" RESET);

        printf(YELLOW "1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("================================\n" RESET);

        printf("Enter your choice: ");
        
        if(scanf("%d", &choice) != 1)
        {
            printf(RED "Invalid input\n" RESET);

            while(getchar() != '\n');

            continue;
        }

        switch(choice)
        {
                    
        case 1:
            // checking whether files are already processed
            if(files_created == 1)
            {
                printf(RED "Input files already processed\n" RESET);
                break;
            }

            // validating command line arguments
            if(files_loaded == 0)
            {
                if(argc < 2)
                {
                    printf(RED "No input files provided in command line\n" RESET);
                    break;
                }

                if(read_and_validate_args(argc, argv, &head) == FAILURE)
                {
                    printf(RED "Validation failed\n" RESET);
                    break;
                }

                files_loaded = 1;

                printf(GREEN "Validation successful\n" RESET);

                printf("Files stored in Slist:\n");

                temp = head;

                while(temp != NULL)
                {
                    printf("%s\n", temp->file_name);
                    temp = temp->link;
                }
            }

            // adding new file data to existing database
            if(create_database(head, hashtable) == SUCCESS)
            {
                database_ready = 1;
                files_created = 1;

                printf(GREEN "Database created successfully\n" RESET);
            }
            else
            {
                printf(RED "Database creation failed\n" RESET);
            }

            break;


            case 2:
                // displaying database
                if(database_ready)
                    display_database(hashtable);
                else
                    printf(RED "Create or update database first\n" RESET);
                break;

            case 3:
                // searching word in database
                if(database_ready)
                {
                    printf("Enter the word to search: ");
                    scanf("%99s", word);

                    search_database(hashtable, word);
                }
                else
                    printf(RED "Create or update database first\n" RESET);
                break;

            case 4:
                // saving database into backup file
                if(database_ready)
                {
                    if(save_database(hashtable) == SUCCESS)
                        printf(GREEN "Database saved successfully\n" RESET);
                    else
                        printf(RED "Database saving failed\n" RESET);
                }
                else
                    printf(RED "Create or update database first\n" RESET);
                break;

            case 5:
                // clearing old database before updating
                free_database(hashtable);

                // updating database from backup file
                if(update_database(hashtable) == SUCCESS)
                {
                    database_ready = 1;
                    printf(GREEN "Database updated successfully\n" RESET);
                }
                else
                {
                    database_ready = 0;
                    printf(RED "Database update failed\n" RESET);
                }
                break;

            case 6:
                printf(GREEN "Exiting Inverted Search\n" RESET);
                return SUCCESS;

            default:
                printf(RED "Invalid choice\n" RESET);
        }
    }

    return SUCCESS;
}
