#include "bigint.h"
#include <stdio.h>
#include <string.h>

static void print_usage(const char *program)
{
    printf("Usage: %s <integer1> <operator> <integer2>\n", program);
    printf("Operators: +  -  *  /\n");
    printf("Example: %s 12345678901234567890 + 987654321\n", program);
}

int main(int argc, char *argv[])
{
    BigInt first, second, result;  // declearartion of linked list 
    int success = 0;

    // initializas the empty linked list 
    init_bigint(&first);    
    init_bigint(&second);
    init_bigint(&result);

    // checking is the cla contains <./a.out><oparand><operattor><oparand>
    if (argc != 4)
    {
        print_usage(argv[0]);
        return 1;
    }

    /* Parse and validate the first operand. */
    if (!parse_bigint(argv[1], &first))
    {
        fprintf(stderr, "Error: first operand is not a valid integer.\n");
        goto cleanup;
    }

    /* Parse and validate the second operand. */
    if (!parse_bigint(argv[3], &second))
    {
        fprintf(stderr, "Error: second operand is not a valid integer.\n");
        goto cleanup;
    }

    /* Select the requested arithmetic operation. */
    if (strcmp(argv[2], "+") == 0)
        success = add_bigints(&first, &second, &result);
    else if (strcmp(argv[2], "-") == 0)
        success = subtract_bigints(&first, &second, &result);
    else if (strcmp(argv[2], "*") == 0)
        success = multiply_bigints(&first, &second, &result);
    else if (strcmp(argv[2], "/") == 0)
    {
        if (second.head == second.tail && second.head->digit == 0)
        {
            fprintf(stderr, "Error: division by zero is not allowed.\n");
            goto cleanup;
        }
        success = divide_bigints(&first, &second, &result);
    }
    else
    {
        fprintf(stderr, "Error: unsupported operator '%s'.\n", argv[2]);
        goto cleanup;
    }

    if (!success)
    {
        fprintf(stderr, "Error: calculation failed (possibly insufficient memory).\n");
        goto cleanup;
    }

    printf("Result: ");
    print_bigint(&result);
    putchar('\n');

cleanup:
    free_bigint(&first);
    free_bigint(&second);
    free_bigint(&result);
    return success ? 0 : 1;
}
