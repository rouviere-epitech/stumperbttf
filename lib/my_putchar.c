/*
** EPITECH PROJECT, 2025
** Head
** File description:
** prints a character to standard output
*/

#include "my.h"

int my_putchar(char c)
{
    if (write(STDOUT, &c, NB_CHAR) == WRITE_ERROR)
        return ERROR;
    return SUCCESS;
}
