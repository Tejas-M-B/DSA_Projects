#include "inverted_search.h"
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    HashTable database;
    char choice;
    char query[LINE_SIZE];
    char database_file[FILE_SIZE] = "database.txt";

    init_database(&database);

    if (argc < 2)
    {
        printf("Usage: %s file1.txt [file2.txt ...]\n", argv[0]);
        printf("You can also load an existing database from the menu.\n");
    }
    else
    {
        create_database(&database, &argv[1], argc - 1);
    }

    while (1)
    {
        printf("\n========== INVERTED SEARCH ==========\n");
        printf("1. Create database\n");
        printf("2. Display database\n");
        printf("3. Search word\n");
        printf("4. Save database\n");
        printf("5. Load database\n");
        printf("6. Update Database\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf(" %c", &choice) != 1)
            break;
        while (getchar() != '\n');

        switch (choice)
        {
            case '1':
            {
                char input[LINE_SIZE];
                char *names[100];
                int count = 0;
                char *token;

                printf("Enter text file names separated by spaces: ");
                if (fgets(input, sizeof(input), stdin) == NULL)
                    break;

                token = strtok(input, " \t\r\n");
                while (token != NULL && count < 100)
                {
                    names[count] = malloc(strlen(token) + 1);
                    if (names[count] == NULL)
                        break;
                    strcpy(names[count], token);
                    count++;
                    token = strtok(NULL, " \t\r\n");
                }

                create_database(&database, names, count);

                for (int i = 0; i < count; i++)
                    free(names[i]);
                break;
            }

            case '2':
                display_database(&database);
                break;

            case '3':
                printf("Enter search word(s): ");
                if (fgets(query, sizeof(query), stdin) != NULL)
                    search_database(&database, query);
                break;

            case '4':
                printf("Enter database file name (default database.txt): ");
                if (fgets(database_file, sizeof(database_file), stdin) != NULL)
                {
                    database_file[strcspn(database_file, "\r\n")] = '\0';
                    if (database_file[0] == '\0')
                        strcpy(database_file, "database.txt");
                }
                save_database(&database, database_file);
                break;

            case '5':
                printf("Enter database file name (default database.txt): ");
                if (fgets(database_file, sizeof(database_file), stdin) != NULL)
                {
                    database_file[strcspn(database_file, "\r\n")] = '\0';
                    if (database_file[0] == '\0')
                        strcpy(database_file, "database.txt");
                }
                load_database(&database, database_file);
                break;

            case '7':
                free_database(&database);
                printf("Exiting Inverted Search.\n");
                return 0;
            
            case '6':
                printf("Enter database file name: ");
                fgets(database_file, sizeof(database_file), stdin);

                database_file[strcspn(database_file, "\n")] = '\0';

                if (database_file[0] == '\0')
                    strcpy(database_file, "database.txt");

                update_database(&database, database_file);
                break;
            default:
                printf("Invalid choice. Enter 1 to 6.\n");
        }
    }

    free_database(&database);
    return 0;
}
