/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** Small string helpers used by the argument parser.
*/

#include "my.h"

int is_digit(char c)
{
    if (c >= '0' && c <= '9')
        return 1;
    return 0;
}

int strings_equal(char const *first, char const *second)
{
    size_t index = 0;

    if (!first || !second)
        return 0;
    while (first[index] != '\0' && second[index] != '\0') {
        if (first[index] != second[index])
            return 0;
        index++;
    }
    return first[index] == '\0' && second[index] == '\0';
}

int string_starts_with(char const *str, char const *prefix)
{
    size_t index = 0;

    if (!str || !prefix)
        return 0;
    while (prefix[index] != '\0') {
        if (str[index] != prefix[index])
            return 0;
        index++;
    }
    return 1;
}
