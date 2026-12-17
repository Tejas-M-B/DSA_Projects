#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>

#define HASH_SIZE 27
#define WORD_SIZE 100
#define FILE_SIZE 256
#define LINE_SIZE 4096
#define MAX_RESULTS 500

typedef struct file_node
{
    char file_name[FILE_SIZE];
    int word_count;
    struct file_node *link;
} FileNode;

typedef struct main_node
{
    char word[WORD_SIZE];
    int file_count;
    FileNode *sub_link;
    struct main_node *link;
} MainNode;

typedef struct
{
    MainNode *table[HASH_SIZE];
} HashTable;

typedef struct
{
    char file_name[FILE_SIZE];
    int score;
} SearchResult;

void init_database(HashTable *database);
int hash_function(const char *word);
int is_valid_text_file(const char *file_name);
int is_file_already_indexed(HashTable *database, const char *file_name);

int create_database(HashTable *database, char *file_names[], int file_count);
int read_datafile(HashTable *database, const char *file_name);
void store_word(HashTable *database, const char *word, const char *file_name);
void display_database(HashTable *database);
void search_database(HashTable *database, const char *query);
int save_database(HashTable *database, const char *database_file);
int load_database(HashTable *database, const char *database_file);
void free_database(HashTable *database);
int update_database(HashTable *database, const char *database_file);

#endif
