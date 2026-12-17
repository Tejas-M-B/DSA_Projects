#include "inverted_search.h"
#include <string.h>
#include <stdlib.h>

void display_database(HashTable *database)
{
    int found = 0;

    printf("\n================ WORD INDEX ================\n");
    printf("%-8s %-20s %-10s %-25s %s\n",
           "Index", "Word", "File count", "File name", "Word count");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main_temp = database->table[i];

        while (main_temp != NULL)
        {
            FileNode *sub_temp = main_temp->sub_link;
            found = 1;

            while (sub_temp != NULL)
            {
                printf("%-8d %-20s %-10d %-25s %d\n",
                       i, main_temp->word, main_temp->file_count,
                       sub_temp->file_name, sub_temp->word_count);
                sub_temp = sub_temp->link;
            }
            main_temp = main_temp->link;
        }
    }

    if (!found)
        printf("Database is empty.\n");
}

int save_database(HashTable *database, const char *database_file)
{
    FILE *file = fopen(database_file, "w");

    if (file == NULL)
    {
        printf("Error: cannot create database file %s\n", database_file);
        return 0;
    }

    for (int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main_temp = database->table[i];

        while (main_temp != NULL)
        {
            FileNode *sub_temp = main_temp->sub_link;

            /* Format: #index;word;file_count;file_name;word_count# */
            while (sub_temp != NULL)
            {
                fprintf(file, "#%d;%s;%d;%s;%d#\n",
                        i, main_temp->word, main_temp->file_count,
                        sub_temp->file_name, sub_temp->word_count);
                sub_temp = sub_temp->link;
            }
            main_temp = main_temp->link;
        }
    }

    fclose(file);
    printf("Database saved successfully in %s\n", database_file);
    return 1;
}

int load_database(HashTable *database, const char *database_file)
{
    FILE *file = fopen(database_file, "r");
    char line[LINE_SIZE];
    int loaded = 0;

    if (file == NULL)
    {
        printf("Error: cannot open database file %s\n", database_file);
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        char *index_text, *word, *file_count_text, *file_name, *word_count_text;
        char *start = line;
        char *end;
        int word_count;

        while (*start == ' ' || *start == '\t')
            start++;
        if (*start != '#')
            continue;

        end = strchr(start + 1, '#');
        if (end == NULL)
            continue;
        *end = '\0';

        index_text = strtok(start + 1, ";");
        word = strtok(NULL, ";");
        file_count_text = strtok(NULL, ";");
        file_name = strtok(NULL, ";");
        word_count_text = strtok(NULL, ";");

        if (index_text == NULL || word == NULL || file_count_text == NULL ||
            file_name == NULL || word_count_text == NULL)
            continue;

        word_count = atoi(word_count_text);
        if (word_count <= 0 || strlen(word) >= WORD_SIZE ||
            strlen(file_name) >= FILE_SIZE)
            continue;

        /* Recreate the stored occurrence count. */
        for (int i = 0; i < word_count; i++)
            store_word(database, word, file_name);

        loaded++;
    }

    fclose(file);
    printf("Loaded %d word/file entries from %s\n", loaded, database_file);
    return 1;
}

void free_database(HashTable *database)
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main_temp = database->table[i];

        while (main_temp != NULL)
        {
            MainNode *next_main = main_temp->link;
            FileNode *sub_temp = main_temp->sub_link;

            while (sub_temp != NULL)
            {
                FileNode *next_sub = sub_temp->link;
                free(sub_temp);
                sub_temp = next_sub;
            }

            free(main_temp);
            main_temp = next_main;
        }

        database->table[i] = NULL;
    }
}

int update_database(HashTable *database, const char *database_file)
{
    FILE *fptr;
    char line[4096];

    int index, file_count, word_count;
    char word[100];
    char file_name[256];

    int loaded = 0;

    // Step 1: Validate database filename
    if (strstr(database_file, ".txt") == NULL)
    {
        printf("Invalid file extension\n");
        return 0;
    }

    // Step 2: Open database file
    fptr = fopen(database_file, "r");

    if (fptr == NULL)
    {
        printf("Unable to open database file\n");
        return 0;
    }

    // Step 3: Check whether file is empty
    if (fgetc(fptr) == EOF)
    {
        printf("Database file is empty\n");
        fclose(fptr);
        return 0;
    }

    rewind(fptr);

    // Step 4: Read database contents
    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        // Step 5: Validate starting and ending magic symbols
        if (line[0] != '#')
        {
            printf("Invalid starting magic string\n");
            continue;
        }

        int len = strlen(line);

        if (line[len - 2] != '#')
        {
            printf("Invalid ending magic string\n");
            continue;
        }

        // Step 6: Extract database information
        if (sscanf(line, "#%d;%99[^;];%d;%255[^;];%d#",
                   &index, word, &file_count,
                   file_name, &word_count) == 5)
        {
            // Step 7: Validate index
            if (index < 0 || index >= HASH_SIZE)
                continue;

            // Step 8: Insert word and file details
            for (int i = 0; i < word_count; i++)
            {
                store_word(database, word, file_name);
            }

            loaded++;
        }
    }

    fclose(fptr);

    if (loaded > 0)
    {
        printf("Database updated successfully\n");
        return 1;
    }

    printf("Database update failed\n");
    return 0;
}