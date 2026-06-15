#include "header.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/* Validate command line arguments */
int validate_cla(int argc, char *argv[],
                 char **num1_str,
                 char **num2_str,
                 char *op)
{
    // Check argument count
    if (argc != 4)
    {
        printf("Error: Invalid number of arguments\n");

        printf("Usage: ./a.out <num1> <operator> <num2>\n");

        printf("Example: ./a.out 45 + 45\n");
        printf("         ./a.out 12 x 12\n");

        return FAILURE;
    }

    int i = 0;

    /* Validate first number */

    // Skip sign if present
    if (argv[1][0] == '+' || argv[1][0] == '-')
        i++;

    // Check empty number
    if (argv[1][i] == '\0')
    {
        printf("Error: Invalid number\n");

        printf("Usage: ./a.out <num1> <operator> <num2>\n");

        return FAILURE;
    }

    // Check all remaining characters are digits
    for (; argv[1][i]; i++)
    {
        if (!isdigit(argv[1][i]))
        {
            printf("Error: Invalid number\n");

            printf("Usage: ./a.out <num1> <operator> <num2>\n");

            return FAILURE;
        }
    }

    /* Validate second number */

    i = 0;

    // Skip sign if present
    if (argv[3][0] == '+' || argv[3][0] == '-')
        i++;

    // Check empty number
    if (argv[3][i] == '\0')
    {
        printf("Error: Invalid number\n");

        printf("Usage: ./a.out <num1> <operator> <num2>\n");

        return FAILURE;
    }

    // Check all remaining characters are digits
    for (; argv[3][i]; i++)
    {
        if (!isdigit(argv[3][i]))
        {
            printf("Error: Invalid number\n");

            printf("Usage: ./a.out <num1> <operator> <num2>\n");

            return FAILURE;
        }
    }

    /* Validate operator */

    // Operator must be single character
    // Allowed operators: +  -  x  /
    if (argv[2][1] != '\0' ||
       (argv[2][0] != '+' &&
        argv[2][0] != '-' &&
        argv[2][0] != '/' &&
        argv[2][0] != 'x'))
    {
        printf("Error: Invalid operator\n");

        printf("Allowed operators: +  -  x  /\n");

        return FAILURE;
    }

    // Store validated values
    *num1_str = argv[1];
    *num2_str = argv[3];
    *op = argv[2][0];

    return SUCCESS;
}

/* Insert node at end */
int insert_last(Dlist **head,
                Dlist **tail,
                int data)
{
    // Create new node
    Dlist *new = malloc(sizeof(Dlist));

    new->data = data;
    new->next = NULL;
    new->prev = NULL;

    // First node case
    if (*head == NULL)
        return *head = *tail = new, SUCCESS;

    // Link new node at end
    (*tail)->next = new;
    new->prev = *tail;

    // Update tail
    *tail = new;

    return SUCCESS;
}

/* Insert node at beginning */
int insert_first(Dlist **head,
                 Dlist **tail,
                 int data)
{
    // Create new node
    Dlist *new = malloc(sizeof(Dlist));

    new->data = data;
    new->next = NULL;
    new->prev = NULL;

    // First node case
    if (*head == NULL)
        return *head = *tail = new, SUCCESS;

    // Link node at beginning
    new->next = *head;
    (*head)->prev = new;

    // Update head
    *head = new;

    return SUCCESS;
}

/* Print linked list */
void print_list(Dlist *head)
{
    while (head)
    {
        printf("%d", head->data);

        head = head->next;
    }
}

/* Compare two numbers */
int compare(Dlist **head1, Dlist **tail1,
            Dlist **head2, Dlist **tail2)
{
    int len1 = 0, len2 = 0;

    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;

    // Calculate length of first number
    while (temp1)
    {
        len1++;
        temp1 = temp1->next;
    }

    // Calculate length of second number
    while (temp2)
    {
        len2++;
        temp2 = temp2->next;
    }

    // Bigger length means bigger number
    if (len1 > len2)
        return 1;

    else if (len1 < len2)
        return -1;

    // If lengths equal,
    // compare digit by digit
    temp1 = *head1;
    temp2 = *head2;

    while (temp1 && temp2)
    {
        if (temp1->data > temp2->data)
            return 1;

        else if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    // Numbers are equal
    return 0;
}

/* Convert string into linked list */
void convert_to_list(char *str,
                     Dlist **head,
                     Dlist **tail)
{
    int i = 0;

    // Skip sign character
    if (str[0] == '+' || str[0] == '-')
        i = 1;

    // Convert each digit into node
    for (; str[i] != '\0'; i++)
    {
        insert_last(head, tail,
                    str[i] - '0');
    }
}