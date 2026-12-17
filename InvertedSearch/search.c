#include "inverted_search.h"
#include <string.h>
#include <ctype.h>

static void add_result(SearchResult results[], int *result_count,
                       const char *file_name, int word_count)
{
    for (int i = 0; i < *result_count; i++)
    {
        if (strcmp(results[i].file_name, file_name) == 0)
        {
            results[i].score += word_count;
            return;
        }
    }

    if (*result_count < MAX_RESULTS)
    {
        strcpy(results[*result_count].file_name, file_name);
        results[*result_count].score = word_count;
        (*result_count)++;
    }
}

void search_database(HashTable *database, const char *query)
{
    char input[LINE_SIZE];
    char word[WORD_SIZE];
    char *token;
    SearchResult results[MAX_RESULTS];
    int result_count = 0;

    if (query == NULL || query[0] == '\0')
    {
        printf("Search query is empty.\n");
        return;
    }

    strncpy(input, query, sizeof(input) - 1);
    input[sizeof(input) - 1] = '\0';

    token = strtok(input, " \t\r\n,.;:!?()[]{}<>/\\\"'");
    while (token != NULL)
    {
        int length = 0;

        for (int i = 0; token[i] != '\0' && length < WORD_SIZE - 1; i++)
        {
            if (isalpha((unsigned char)token[i]))
                word[length++] = (char)tolower((unsigned char)token[i]);
        }
        word[length] = '\0';

        if (length > 0)
        {
            int index = hash_function(word);
            MainNode *main_temp = database->table[index];

            while (main_temp != NULL && strcmp(main_temp->word, word) != 0)
                main_temp = main_temp->link;

            if (main_temp != NULL)
            {
                FileNode *sub_temp = main_temp->sub_link;

                while (sub_temp != NULL)
                {
                    add_result(results, &result_count,
                               sub_temp->file_name, sub_temp->word_count);
                    sub_temp = sub_temp->link;
                }
            }
        }

        token = strtok(NULL, " \t\r\n,.;:!?()[]{}<>/\\\"'");
    }

    if (result_count == 0)
    {
        printf("No matching files found.\n");
        return;
    }

    /* Sort results by score in descending order. */
    for (int i = 0; i < result_count - 1; i++)
    {
        for (int j = i + 1; j < result_count; j++)
        {
            if (results[j].score > results[i].score)
            {
                SearchResult temp = results[i];
                results[i] = results[j];
                results[j] = temp;
            }
        }
    }

    printf("\nSearch results (highest match first):\n");
    printf("-------------------------------------\n");
    for (int i = 0; i < result_count; i++)
        printf("%-30s matches/occurrences: %d\n",
               results[i].file_name, results[i].score);
}
