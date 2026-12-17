#include "inverted_search.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

void init_database(HashTable *database)
{
    for (int i = 0; i < HASH_SIZE; i++)
        database->table[i] = NULL;
}

int hash_function(const char *word)
{
    unsigned char first = (unsigned char)word[0];

    if (isalpha(first))
        return tolower(first) - 'a';

    return 26;
}

int is_valid_text_file(const char *file_name)
{
    size_t length = strlen(file_name);
    FILE *file;

    if (length < 4 || strcmp(file_name + length - 4, ".txt") != 0)
        return 0;

    file = fopen(file_name, "r");
    if (file == NULL)
        return 0;

    fclose(file);
    return 1;
}

int is_file_already_indexed(HashTable *database, const char *file_name)
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *main_temp = database->table[i];

        while (main_temp != NULL)
        {
            FileNode *sub_temp = main_temp->sub_link;

            while (sub_temp != NULL)
            {
                if (strcmp(sub_temp->file_name, file_name) == 0)
                    return 1;
                sub_temp = sub_temp->link;
            }
            main_temp = main_temp->link;
        }
    }
    return 0;
}

void store_word(HashTable *database, const char *word, const char *file_name)
{
    int index;
    MainNode *main_temp;
    FileNode *sub_temp;

    if (word[0] == '\0')
        return;

    index = hash_function(word);
    main_temp = database->table[index];

    while (main_temp != NULL && strcmp(main_temp->word, word) != 0)
        main_temp = main_temp->link;

    if (main_temp == NULL)
    {
        MainNode *new_main = calloc(1, sizeof(MainNode));
        if (new_main == NULL)
            return;

        strcpy(new_main->word, word);
        new_main->file_count = 0;
        new_main->sub_link = NULL;
        new_main->link = database->table[index];
        database->table[index] = new_main;
        main_temp = new_main;
    }

    sub_temp = main_temp->sub_link;
    while (sub_temp != NULL)
    {
        if (strcmp(sub_temp->file_name, file_name) == 0)
        {
            sub_temp->word_count++;
            return;
        }
        sub_temp = sub_temp->link;
    }

    {
        FileNode *new_file = calloc(1, sizeof(FileNode));
        if (new_file == NULL)
            return;

        strcpy(new_file->file_name, file_name);
        new_file->word_count = 1;
        new_file->link = main_temp->sub_link;
        main_temp->sub_link = new_file;
        main_temp->file_count++;
    }
}

int read_datafile(HashTable *database, const char *file_name)
{
    FILE *file = fopen(file_name, "r");
    char word[WORD_SIZE];
    int length = 0;
    int ch;

    if (file == NULL)
    {
        printf("Error: unable to open %s\n", file_name);
        return 0;
    }

    while ((ch = fgetc(file)) != EOF)
    {
        if (isalpha((unsigned char)ch))
        {
            if (length < WORD_SIZE - 1)
                word[length++] = (char)tolower((unsigned char)ch);
        }
        else if (length > 0)
        {
            word[length] = '\0';
            store_word(database, word, file_name);
            length = 0;
        }
    }

    if (length > 0)
    {
        word[length] = '\0';
        store_word(database, word, file_name);
    }

    fclose(file);
    return 1;
}

int create_database(HashTable *database, char *file_names[], int file_count)
{
    int added = 0;

    for (int i = 0; i < file_count; i++)
    {
        if (!is_valid_text_file(file_names[i]))
        {
            printf("Skipping %s: file must exist and have .txt extension.\n",
                   file_names[i]);
            continue;
        }

        if (is_file_already_indexed(database, file_names[i]))
        {
            printf("Skipping %s: already indexed.\n", file_names[i]);
            continue;
        }

        if (read_datafile(database, file_names[i]))
        {
            printf("Indexed: %s\n", file_names[i]);
            added++;
        }
    }

    if (added == 0)
        printf("No new files were indexed.\n");

    return added;
}
