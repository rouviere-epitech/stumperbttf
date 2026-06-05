/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** Parse numeric counters for -n and -c.
*/

#include "my.h"

int parse_count(char const *str, size_t *count)
{
    size_t value = 0;
    size_t digit = 0;
    int index = 0;

    if (!str || !count || str[0] == '\0')
        return ERROR;
    while (str[index] != '\0') {
        if (is_digit(str[index]) == 0)
            return ERROR;
        digit = (size_t)(str[index] - '0');
        if (value > (SIZE_MAX - digit) / 10)
            return ERROR;
        value = value * 10 + digit;
        index++;
    }
    *count = value;
    return SUCCESS;
}
