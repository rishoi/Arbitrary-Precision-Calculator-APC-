#include "header.h"
#include <stdio.h>

int divi(Dlist **head1, Dlist **tail1,
         Dlist **head2, Dlist **tail2,
         Dlist **res_head, Dlist **res_tail)
{
    // Check division by zero
    if (*head2 == NULL ||
       ((*head2)->data == 0 && (*head2)->next == NULL))
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    } 

    // Initialize result list as empty
    *res_head = NULL;
    *res_tail = NULL;

    // If dividend < divisor
    // quotient = 0
    if (compare(head1, tail1, head2, tail2) < 0)
    {
        insert_last(res_head, res_tail, 0);
        return SUCCESS;
    }

    // Temporary list used for division process
    Dlist *temp_head = NULL, *temp_tail = NULL;

    // Start from first digit of dividend
    Dlist *ptr = *head1;

    while (ptr)
    {
        // Bring down one digit from dividend
        insert_last(&temp_head, &temp_tail, ptr->data);

        // Remove leading zeros from temp number
        while (temp_head &&
               temp_head->data == 0 &&
               temp_head->next)
        {
            Dlist *t = temp_head;

            temp_head = temp_head->next;
            temp_head->prev = NULL;

            free(t);
        }

        // Count how many times divisor can be subtracted
        int count = 0;

        // Repeat subtraction until temp < divisor
        while (compare(&temp_head, &temp_tail,
                       head2, tail2) >= 0)
        {
            Dlist *new_head = NULL, *new_tail = NULL;

            // temp = temp - divisor
            sub(&temp_head, &temp_tail,
                head2, tail2,
                &new_head, &new_tail);

            // Free old temp list
            while (temp_head)
            {
                Dlist *t = temp_head;
                temp_head = temp_head->next;
                free(t);
            }

            // Update temp with subtraction result
            temp_head = new_head;
            temp_tail = new_tail;

            // Increment quotient digit
            count++;
        }

        // Store quotient digit in result
        insert_last(res_head, res_tail, count);

        // Move to next digit of dividend
        ptr = ptr->next;
    }

    // Remove leading zeros in quotient
    while (*res_head &&
           (*res_head)->data == 0 &&
           (*res_head)->next)
    {
        Dlist *t = *res_head;

        *res_head = (*res_head)->next;
        (*res_head)->prev = NULL;

        free(t);
    }

    return SUCCESS;
}