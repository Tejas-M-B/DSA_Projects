#include "bigint.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/* Create an empty number. */
void init_bigint(BigInt *num)
{
    num->head = NULL;
    num->tail = NULL;
    num->sign = 1;
}

/* Release every node and reset the number. */
void free_bigint(BigInt *num)
{
    Node *current = num->head;

    while (current != NULL)
    {
        Node *next = current->next;
        free(current);
        current = next;
    }

    init_bigint(num);
}

/* Add a digit at the most-significant end. */
static int append_digit(BigInt *num, int digit)
{
    Node *node = (Node *)malloc(sizeof(Node));

    if (node == NULL)
        return 0;

    node->digit = digit;
    node->prev = num->tail;
    node->next = NULL;

    if (num->tail != NULL)
        num->tail->next = node;
    else
        num->head = node;

    num->tail = node;
    return 1;
}

/* Add a digit at the least-significant end. */
static int prepend_digit(BigInt *num, int digit)
{
    Node *node = (Node *)malloc(sizeof(Node));

    if (node == NULL)
        return 0;

    node->digit = digit;
    node->prev = NULL;
    node->next = num->head;

    if (num->head != NULL)
        num->head->prev = node;
    else
        num->tail = node;

    num->head = node;
    return 1;
}

/* Remove unnecessary zeros from the most-significant end. */
static void normalize(BigInt *num)
{
    while (num->tail != NULL && num->tail->digit == 0 &&
           num->head != num->tail)
    {
        Node *old_tail = num->tail;
        num->tail = old_tail->prev;
        num->tail->next = NULL;
        free(old_tail);
    }

    if (num->head == NULL)
        append_digit(num, 0);

    if (num->head == num->tail && num->head->digit == 0)
        num->sign = 1;
}

/* Validate and convert a decimal string into a DLL. */
int parse_bigint(const char *text, BigInt *num)
{
    size_t i = 0;
    size_t len;

    init_bigint(num);

    if (text == NULL || text[0] == '\0')
        return 0;

    if (text[i] == '+' || text[i] == '-')
    {
        if (text[i] == '-')
            num->sign = -1;
        i++;
    }

    if (text[i] == '\0')
        return 0;

    len = strlen(text);

    for (; i < len; i++)
    {
        if (!isdigit((unsigned char)text[i]))
        {
            free_bigint(num);
            return 0;
        }
    }

    /* Store digits in reverse order: head is the units digit. */
    i = len;
    while (i > 0)
    {
        int digit;

        i--;
        if (text[i] == '+' || text[i] == '-')
            break;

        digit = text[i] - '0';
        if (!append_digit(num, digit))
        {
            free_bigint(num);
            return 0;
        }
    }

    if (num->head == NULL)
    {
        free_bigint(num);
        return 0;
    }

    normalize(num);
    return 1;
}

/* Print from the most-significant digit to the least-significant digit. */
void print_bigint(const BigInt *num)
{
    Node *current;

    if (num->sign < 0 &&
        !(num->head == num->tail && num->head->digit == 0))
        putchar('-');

    current = num->tail;
    while (current != NULL)
    {
        printf("%d", current->digit);
        current = current->prev;
    }
}

/* Compare magnitudes only: returns -1, 0, or 1. */
int compare_abs(const BigInt *a, const BigInt *b)
{
    Node *pa;
    Node *pb;

    if (a->tail == NULL && b->tail == NULL)
        return 0;
    if (a->tail == NULL)
        return -1;
    if (b->tail == NULL)
        return 1;

    pa = a->tail;
    pb = b->tail;

    /* Count digits by walking backward only after checking lengths. */
    {
        size_t la = 0, lb = 0;
        Node *p;
        for (p = a->head; p != NULL; p = p->next) la++;
        for (p = b->head; p != NULL; p = p->next) lb++;
        if (la > lb) return 1;
        if (la < lb) return -1;
    }

    while (pa != NULL && pb != NULL)
    {
        if (pa->digit > pb->digit) return 1;
        if (pa->digit < pb->digit) return -1;
        pa = pa->prev;
        pb = pb->prev;
    }

    return 0;
}

/* Add magnitudes. */
static int add_abs(const BigInt *a, const BigInt *b, BigInt *result)
{
    Node *pa = a->head;
    Node *pb = b->head;
    int carry = 0;

    init_bigint(result);

    while (pa != NULL || pb != NULL || carry != 0)
    {
        int sum = carry;

        if (pa != NULL) { sum += pa->digit; pa = pa->next; }
        if (pb != NULL) { sum += pb->digit; pb = pb->next; }

        if (!append_digit(result, sum % 10))
        {
            free_bigint(result);
            return 0;
        }
        carry = sum / 10;
    }

    normalize(result);
    return 1;
}

/* Subtract magnitudes; caller must ensure a >= b. */
static int sub_abs(const BigInt *a, const BigInt *b, BigInt *result)
{
    Node *pa = a->head;
    Node *pb = b->head;
    int borrow = 0;

    init_bigint(result);

    while (pa != NULL)
    {
        int digit = pa->digit - borrow - (pb != NULL ? pb->digit : 0);

        if (digit < 0)
        {
            digit += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        if (!append_digit(result, digit))
        {
            free_bigint(result);
            return 0;
        }

        pa = pa->next;
        if (pb != NULL) pb = pb->next;
    }

    normalize(result);
    return 1;
}

/* Signed addition. */
int add_bigints(const BigInt *a, const BigInt *b, BigInt *result)
{
    int cmp;

    if (a->sign == b->sign)
    {
        if (!add_abs(a, b, result)) return 0;
        result->sign = a->sign;
    }
    else
    {
        cmp = compare_abs(a, b);
        if (cmp == 0)
        {
            init_bigint(result);
            if (!append_digit(result, 0)) return 0;
            result->sign = 1;
        }
        else if (cmp > 0)
        {
            if (!sub_abs(a, b, result)) return 0;
            result->sign = a->sign;
        }
        else
        {
            if (!sub_abs(b, a, result)) return 0;
            result->sign = b->sign;
        }
    }

    normalize(result);
    return 1;
}

/* Signed subtraction: a - b. */
int subtract_bigints(const BigInt *a, const BigInt *b, BigInt *result)
{
    BigInt temp = *b;
    temp.sign = -temp.sign;
    return add_bigints(a, &temp, result);
}

/* Grade-school multiplication using a temporary digit array. */
int multiply_bigints(const BigInt *a, const BigInt *b, BigInt *result)
{
    size_t na = 0, nb = 0, i, j, k;
    Node *p;
    int *digits;

    for (p = a->head; p != NULL; p = p->next) na++;
    for (p = b->head; p != NULL; p = p->next) nb++;

    init_bigint(result);

    if (na == 0 || nb == 0)
        return append_digit(result, 0);

    digits = (int *)calloc(na + nb + 1, sizeof(int));
    if (digits == NULL)
        return 0;

    i = 0;
    for (p = a->head; p != NULL; p = p->next, i++)
    {
        Node *q = b->head;
        j = 0;
        while (q != NULL)
        {
            digits[i + j] += p->digit * q->digit;
            q = q->next;
            j++;
        }
    }

    for (k = 0; k < na + nb; k++)
    {
        digits[k + 1] += digits[k] / 10;
        digits[k] %= 10;
    }

    for (k = 0; k < na + nb + 1; k++)
    {
        if (!append_digit(result, digits[k]))
        {
            free(digits);
            free_bigint(result);
            return 0;
        }
    }

    free(digits);
    result->sign = a->sign * b->sign;
    normalize(result);
    return 1;
}

/* Multiply a positive remainder by 10 and add the next digit. */
static int shift_add_digit(BigInt *num, int digit)
{
    if (num->head == NULL)
        return append_digit(num, digit);

    return prepend_digit(num, digit);
}

/* Divide magnitudes using decimal long division. */
static int div_abs(const BigInt *a, const BigInt *b, BigInt *quotient)
{
    Node *p;
    BigInt remainder;
    int *input_digits;
    size_t count = 0, index = 0;

    init_bigint(quotient);
    init_bigint(&remainder);

    if (b->head == NULL ||
        (b->head == b->tail && b->head->digit == 0))
        return 0;

    for (p = a->head; p != NULL; p = p->next) count++;
    input_digits = (int *)malloc(count * sizeof(int));
    if (input_digits == NULL) return 0;

    /* Copy dividend digits in most-significant-first order. */
    for (p = a->tail; p != NULL; p = p->prev)
        input_digits[index++] = p->digit;

    /* Process one dividend digit at a time. */
    for (index = 0; index < count; index++)
    {
        int qdigit = 0;

        if (!shift_add_digit(&remainder, input_digits[index]))
        {
            free(input_digits);
            free_bigint(&remainder);
            return 0;
        }

        normalize(&remainder);

        while (compare_abs(&remainder, b) >= 0)
        {
            BigInt temp;
            if (!sub_abs(&remainder, b, &temp))
            {
                free(input_digits);
                free_bigint(&remainder);
                free_bigint(quotient);
                return 0;
            }
            free_bigint(&remainder);
            remainder = temp;
            qdigit++;
        }

        /* Insert each quotient digit at the head to store LSF-first. */
        if (!prepend_digit(quotient, qdigit))
        {
            free(input_digits);
            free_bigint(&remainder);
            free_bigint(quotient);
            return 0;
        }
    }

    free(input_digits);
    free_bigint(&remainder);
    normalize(quotient);
    return 1;
}

/* Signed integer division; quotient truncates toward zero. */
int divide_bigints(const BigInt *a, const BigInt *b, BigInt *result)
{
    if (b->head == NULL ||
        (b->head == b->tail && b->head->digit == 0))
        return 0;

    if (!div_abs(a, b, result))
        return 0;

    result->sign = a->sign * b->sign;
    normalize(result);
    return 1;
}
