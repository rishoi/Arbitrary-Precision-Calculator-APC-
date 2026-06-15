#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Macros for function return status
#define SUCCESS 0
#define FAILURE -1

// Doubly linked list node
typedef struct node
{
    int data;              // Stores single digit
    struct node *prev;     // Pointer to previous node
    struct node *next;     // Pointer to next node
} Dlist;

/* FUNCTION DECLARATIONS */

// Addition of two large numbers
int add(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail);

// Subtraction of two large numbers
int sub(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail);

// Multiplication of two large numbers
int mul(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail);

// Division of two large numbers
int divi(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail);

// Compare two numbers
// Returns:
//  1  -> first number greater
//  0  -> both equal
// -1  -> second number greater
int compare(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2);

// Validate command line arguments
int validate_cla(int argc, char *argv[],char **num1, char **num2,char *op);

// Check sign of number
int get_sign(char *num);

// Print linked list number
void print_list(Dlist *head);

// Insert node at end
int insert_last(Dlist **head, Dlist **tail, int data);

// Insert node at beginning
int insert_first(Dlist **head, Dlist **tail, int data);

// Convert string number into linked list
void convert_to_list(char *str,Dlist **head,Dlist **tail);

// Remove leading zeros
// void remove_leading_zeros(Dlist **head);

#endif