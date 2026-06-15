#include "header.h"
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

int sub(Dlist **head1, Dlist **tail1,
        Dlist **head2, Dlist **tail2,
        Dlist **res_head, Dlist **res_tail)
{
    // Check whether input lists are valid
    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    // Initialize result list
    *res_head = NULL;
    *res_tail = NULL;

    int sign = 0;

    // Compare both numbers
    // If num1 < num2,
    // subtraction should happen as num2 - num1
    if (compare(head1, tail1,
                head2, tail2) < 0)
    {
        sign = 1;
    }

    Dlist *big_head, *big_tail;
    Dlist *small_head, *small_tail;

    // Decide bigger and smaller number
    if (sign)
    {
        big_head = *head2;
        big_tail = *tail2;

        small_head = *head1;
        small_tail = *tail1;
    }
    else
    {
        big_head = *head1;
        big_tail = *tail1;

        small_head = *head2;
        small_tail = *tail2;
    }

    // Start subtraction from last digit
    Dlist *p1 = big_tail;
    Dlist *p2 = small_tail;

    int borrow = 0;

    // Continue until both lists end
    while (p1 != NULL || p2 != NULL)
    {
        // Get digits
        int x = (p1) ? p1->data : 0;
        int y = (p2) ? p2->data : 0;

        // Perform subtraction with borrow
        int diff = x - y - borrow;

        // If negative,
        // borrow from next digit
        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        // Store digit in result
        insert_first(res_head, res_tail, diff);

        // Move to previous digits
        if (p1)
            p1 = p1->prev;

        if (p2)
            p2 = p2->prev;
    }

    // Remove leading zeros
    // Example: 00045 → 45
    while (*res_head &&
           (*res_head)->data == 0 &&
           (*res_head)->next)
    {
        Dlist *temp = *res_head;

        *res_head = (*res_head)->next;
        (*res_head)->prev = NULL;

        free(temp);
    }

    return SUCCESS;
}