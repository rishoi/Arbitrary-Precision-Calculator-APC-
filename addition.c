#include "header.h"
#include <stdio.h>

int add(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail)
{
    // Check whether input lists are valid
    if (head1 == NULL || head2 == NULL)
        return FAILURE;

    // Initialize result list as empty
    *res_head = NULL;
    *res_tail = NULL;

    int carry = 0;

    // Start traversal from last digit (tail)
    Dlist *t1 = *tail1;
    Dlist *t2 = *tail2;

    // Continue until:
    // 1. first list ends
    // 2. second list ends
    // 3. carry becomes 0
    while (t1 != NULL || t2 != NULL || carry != 0)
    {
        // Initialize sum with previous carry
        int sum = carry;

        // Add digit from first number
        if (t1 != NULL)
        {
            sum += t1->data;

            // Move to previous digit
            t1 = t1->prev;
        }

        // Add digit from second number
        if (t2 != NULL)
        {
            sum += t2->data;

            // Move to previous digit
            t2 = t2->prev;
        }

        // Extract carry for next iteration
        carry = sum / 10;

        // Store current digit in result
        // (insert at beginning because addition starts from LSB)
        insert_first(res_head, res_tail, sum % 10);
    }

    // Remove extra leading zeros
    while (*res_head &&
           (*res_head)->data == 0 &&
           (*res_head)->next)
    {
        Dlist *temp = *res_head;

        // Move head to next node
        *res_head = (*res_head)->next;
        (*res_head)->prev = NULL;

        // Delete old zero node
        free(temp);
    }

    return SUCCESS;
}