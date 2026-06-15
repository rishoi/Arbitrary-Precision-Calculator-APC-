/*
Name        : RISHA A
Admission ID: 25040A_011

Project Title:
APC Precision Calculator (APC)

Description:
This project implements an Arbitrary/Advanced Precision Calculator
using linked list data structures in the C programming language.

The calculator performs arithmetic operations on very large numbers
that cannot be handled using normal integer data types.

Operations supported:
1. Addition
2. Subtraction
3. Multiplication
4. Division

The project is modularized using multiple source files and a Makefile
for separate compilation and easy project management.

Files Used:
- main.c
- addition.c
- subtraction.c
- multiplication.c
- division.c
- operations_helpers.c
- header.h
- Makefile
*/
#include "header.h"
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

/* Function to check sign of number */
int get_sign(char *num)
{
    // If first character is '-'
    // number is negative
    if (num[0] == '-')
        return -1;

    // Otherwise positive
    return 1;
}

int main(int argc, char *argv[])
{
    char operator;

    // Linked lists for first number
    Dlist *head1 = NULL, *tail1 = NULL;

    // Linked lists for second number
    Dlist *head2 = NULL, *tail2 = NULL;

    // Linked list for result
    Dlist *res_head = NULL, *res_tail = NULL;

    char *num1_str;
    char *num2_str;

    // Validate command line arguments
    if (validate_cla(argc, argv,
                     &num1_str,
                     &num2_str,
                     &operator) != SUCCESS)
    {
        return FAILURE;
    }

    // Get sign of both numbers
    int sign1 = get_sign(num1_str);
    int sign2 = get_sign(num2_str);

    // Variable to store final result sign
    int final_sign = 1;

    // Convert string numbers into linked lists
    convert_to_list(num1_str, &head1, &tail1);
    convert_to_list(num2_str, &head2, &tail2);

    // Compare two numbers
    int cmp = compare(&head1, &tail1,
                      &head2, &tail2);

    // Perform operation based on operator
    switch (operator)
    {
        case '+':

            // Same sign → normal addition
            if (sign1 == sign2)
            {
                add(&head1, &tail1,
                    &head2, &tail2,
                    &res_head, &res_tail);

                final_sign = sign1;
            }
            else
            {
                // Different sign → subtraction
                sub(&head1, &tail1,
                    &head2, &tail2,
                    &res_head, &res_tail);

                // Result sign depends on bigger number
                final_sign = (cmp >= 0) ? sign1 : sign2;
            }
            break;

        case '-':

            // Different sign → addition
            if (sign1 != sign2)
            {
                add(&head1, &tail1,
                    &head2, &tail2,
                    &res_head, &res_tail);

                final_sign = sign1;
            }
            else
            {
                // Same sign → subtraction
                sub(&head1, &tail1,
                    &head2, &tail2,
                    &res_head, &res_tail);

                // Decide final sign
                final_sign = (cmp >= 0) ? sign1 : -sign1;
            }
            break;

        case 'x':

            // Multiplication
            mul(&head1, &tail1,
                &head2, &tail2,
                &res_head, &res_tail);

            // Sign rule:
            // same sign = positive
            // different sign = negative
            final_sign = sign1 * sign2;
            break;

        case '/':

            // Division
            if (divi(&head1, &tail1,
                     &head2, &tail2,
                     &res_head, &res_tail) == FAILURE)
            {
                return FAILURE;
            }

            // Sign rule for division
            final_sign = sign1 * sign2;
            break;

        default:
            printf("Invalid operator\n");
            return FAILURE;
    }

    // If result list empty
    if (res_head == NULL)
    {
        printf("0\n");
        return SUCCESS;
    }

    // Print negative sign if result is negative
    // but avoid printing -0
    if (final_sign == -1 &&
       !(res_head->data == 0 && res_head->next == NULL))
    {
        printf("-");
    }

    // Print result list
    print_list(res_head);

    printf("\n");

    return SUCCESS;
}