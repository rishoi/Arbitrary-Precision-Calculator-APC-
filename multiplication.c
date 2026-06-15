#include "header.h"
#include <stdio.h>

int mul(Dlist **head1, Dlist **tail1,
        Dlist **head2, Dlist **tail2,
        Dlist **res_head, Dlist **res_tail)
{
    // Check whether lists are valid
    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    Dlist *l1_temp, *l2_temp;

    // Temporary lists
    Dlist *temp_h = NULL, *temp_t = NULL;

    // Final multiplication result
    Dlist *final_h = NULL, *final_t = NULL;

    // Sum list used while adding partial products
    Dlist *sum_h = NULL, *sum_t = NULL;

    int pos = 0;      // Position for appending zeros
    int carry;
    int product;
    int digit2;

    *res_head = *res_tail = NULL;

    // If first number is 0
    if ((*head1)->data == 0 &&
        (*head1)->next == NULL)
    {
        insert_last(res_head, res_tail, 0);
        return SUCCESS;
    }

    // If second number is 0
    if ((*head2)->data == 0 &&
        (*head2)->next == NULL)
    {
        insert_last(res_head, res_tail, 0);
        return SUCCESS;
    }

    // Traverse second number from last digit
    for (l2_temp = *tail2;
         l2_temp != NULL;
         l2_temp = l2_temp->prev)
    {
        temp_h = temp_t = NULL;

        carry = 0;

        // Current digit of second number
        digit2 = l2_temp->data;

        // If digit is 0, skip multiplication
        if (digit2 == 0)
        {
            pos++;
            continue;
        }

        // Multiply digit2 with every digit of first number
        for (l1_temp = *tail1;
             l1_temp != NULL;
             l1_temp = l1_temp->prev)
        {
            product = (l1_temp->data * digit2) + carry;

            // Store current digit
            insert_first(&temp_h, &temp_t,
                         product % 10);

            // Update carry
            carry = product / 10;
        }

        // Insert remaining carry
        if (carry)
            insert_first(&temp_h, &temp_t, carry);

        // Add trailing zeros based on position
        // Example:
        // 123 × 45
        //      615
        // +   4920
        for (int i = 0; i < pos; i++)
            insert_last(&temp_h, &temp_t, 0);

        // First partial product
        if (final_h == NULL)
        {
            final_h = temp_h;
            final_t = temp_t;
        }
        else
        {
            sum_h = sum_t = NULL;

            // Add previous result + current partial product
            add(&final_h, &final_t,
                &temp_h, &temp_t,
                &sum_h, &sum_t);

            // Free old final list
            while (final_h)
            {
                Dlist *t = final_h;

                final_h = final_h->next;

                free(t);
            }

            // Free temporary list
            while (temp_h)
            {
                Dlist *t = temp_h;

                temp_h = temp_h->next;

                free(t);
            }

            // Update final result
            final_h = sum_h;
            final_t = sum_t;
        }

        // Increase zero position
        pos++;
    }

    // Store final result
    *res_head = final_h;
    *res_tail = final_t;

    // Remove leading zeros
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