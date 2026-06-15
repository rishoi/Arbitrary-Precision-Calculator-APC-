# Arbitrary Precision Calculator (APC)

A command-line calculator developed in C that performs arithmetic operations on integers of arbitrary size. The project overcomes the limitations of built-in data types by representing numbers using a doubly linked list and performing digit-by-digit arithmetic operations.

## Features

* Supports Addition, Subtraction, Multiplication, and Division.
* Handles integers larger than native C data type limits.
* Uses a doubly linked list for number representation.
* Performs arithmetic operations without relying on external libraries.
* Validates command-line arguments and operators.
* Handles positive and negative numbers correctly.
* Removes unnecessary leading zeros from input and output.
* Implements dynamic memory management for efficient data handling.

## Working

The program accepts two operands and an arithmetic operator through command-line arguments. The operands are stored digit by digit in a doubly linked list. Based on the selected operation, the corresponding arithmetic algorithm is executed and the result is displayed to the user.

## Project Structure

├── main.c

├── addition.c

├── substraction.c

├── multiplication.c

├── division.c

├── operations_helpers.c

├── header.h

└── Makefile
