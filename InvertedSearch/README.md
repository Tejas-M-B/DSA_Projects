# Inverted Search (C)

## Project structure

- `main.c` - menu and program entry point
- `inverted_search.h` - structures, constants, and function declarations
- `index.c` - hashing, file validation, word extraction, and indexing
- `search.c` - query parsing, searching, scoring, and result sorting
- `database.c` - display, save, load, and memory cleanup
- `Makefile` - build instructions
- `file1.txt`, `file2.txt`, `file3.txt` - sample input files

## Data structure

The project uses a hash table with 27 buckets:
- indexes 0 to 25 represent `a` to `z`
- index 26 stores words that do not begin with an alphabetic character

Each bucket contains a linked list of unique words. Every word node has a second
linked list containing filenames and the number of times the word occurs in
each file.

Words are converted to lowercase. Only alphabetic characters are considered
part of words; punctuation, digits, and whitespace act as delimiters.

## Compile

```bash
make
```

Or compile manually:

```bash
gcc -Wall -Wextra -std=c11 main.c index.c search.c database.c -o inverted_search
```

## Run

Pass one or more `.txt` files as command-line arguments:

```bash
./inverted_search file1.txt file2.txt file3.txt
```

The program indexes these files first and then displays the menu.

You can also choose option 1 to add more text files while the program is running.

## Menu

1. Create database / Add files
2. Display database
3. Search word(s)
4. Save database
5. Load database
6. Exit

### Example search

Enter option `3`, then enter:

```text
flower red
```

Files containing either search word are displayed. The score is the sum of
the stored occurrence counts for the query words. Results are sorted from
highest score to lowest score.

### Save and load

Choose option `4` to save the index to `database.txt` (or another filename).
Choose option `5` in a later run to load the saved index.

The saved text format follows the supplied project specification:

```text
#index;word;file_count;file_name;word_count#
```

One record is written for each word/file pair.

## Important notes

- Do not add the same file twice in one running session; duplicate file names
  are skipped.
- When loading a database, load it into an empty database to avoid combining
  duplicate entries. If you need to replace the current in-memory database,
  exit and restart before loading.
- The program does not remove stop words such as "is", "the", or "and". The
  project brief describes stop-word removal as an optional space-saving
  improvement, not a mandatory requirement.
- The score is occurrence-based, not a TF-IDF relevance score.
