#ifndef BIGINT_H
#define BIGINT_H

#include <stddef.h>

typedef struct Node
{
    int digit;              /* Stores one decimal digit: 0 to 9 */
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct BigInt
{
    Node *head;             /* Least significant digit */
    Node *tail;             /* Most significant digit */
    int sign;               /* 1 for positive, -1 for negative */
} BigInt;

void init_bigint(BigInt *num);  // initiates the linked list in begining 
void free_bigint(BigInt *num);  // frees the alloted memory for the linked list 
int parse_bigint(const char *text, BigInt *num);  // validate the input from CLA and convert to int and stors in the DLL
void print_bigint(const BigInt *num);  // prints the result 

int compare_abs(const BigInt *a, const BigInt *b);
int add_bigints(const BigInt *a, const BigInt *b, BigInt *result);
int subtract_bigints(const BigInt *a, const BigInt *b, BigInt *result);
int multiply_bigints(const BigInt *a, const BigInt *b, BigInt *result);
int divide_bigints(const BigInt *a, const BigInt *b, BigInt *result);

#endif
