/*
** EPITECH PROJECT, 2026
** HEAD
** File description:
** Command line option parsing.
*/

#include <stdlib.h>
#include "my.h"

static int set_count_and_mode(head_options_t *options,
    char const *str, enum head_mode_e mode)
{
    if (parse_count(str, &options->count) == -1)
        return -1;
    options->mode = mode;
    return 0;
}

static int parse_count_option(int argc, char **argv,
    int *index, head_options_t *options)
{
    char const *arg = argv[*index];

    if (arg[2] != '\0')
        return set_count_and_mode(options,
            &arg[2],
            arg[1] == 'c' ? HEAD_BYTES : HEAD_LINES);
    if (*index + 1 >= argc)
        return -1;
    *index += 1;
    return set_count_and_mode(options,
        argv[*index],
        arg[1] == 'c' ? HEAD_BYTES : HEAD_LINES);
}

static int parse_long_count_option(int argc, char **argv, int *index,
    head_options_t *options)
{
    char const *arg = argv[*index];

    if (*index + 1 >= argc)
        return -1;
    *index += 1;
    return set_count_and_mode(options,
        argv[*index],
        strings_equal(arg, "--bytes") ?
        HEAD_BYTES : HEAD_LINES);
}

static int parse_long_option(int argc, char **argv, int *index,
    head_options_t *options)
{
    char const *arg = argv[*index];

    if (strings_equal(arg, "--quiet") || strings_equal(arg, "--silent")) {
        options->header_mode = HEAD_HEADER_QUIET;
        return 0;
    }
    if (strings_equal(arg, "--verbose")) {
        options->header_mode = HEAD_HEADER_VERBOSE;
        return 0;
    }
    if (string_starts_with(arg, "--lines="))
        return set_count_and_mode(options, arg + 8, HEAD_LINES);
    if (string_starts_with(arg, "--bytes="))
        return set_count_and_mode(options, arg + 8, HEAD_BYTES);
    if (strings_equal(arg, "--lines") || strings_equal(arg, "--bytes"))
        return parse_long_count_option(argc, argv, index, options);
    return -1;
}

static int parse_short_option(int argc, char **argv, int *index,
    head_options_t *options)
{
    char const *arg = argv[*index];

    if (strings_equal(arg, "-q") || strings_equal(arg, "-s")) {
        options->header_mode = HEAD_HEADER_QUIET;
        return 0;
    }
    if (strings_equal(arg, "-v")) {
        options->header_mode = HEAD_HEADER_VERBOSE;
        return 0;
    }
    if (arg[1] == 'n' || arg[1] == 'c')
        return parse_count_option(argc, argv, index, options);
    return -1;
}

static int parse_arg_type(int argc, char **argv, int *index,
    head_options_t *options)
{
    if (argv[*index][1] == '-')
        return parse_long_option(argc, argv, index, options);
    return parse_short_option(argc, argv, index, options);
}

static int get_status(char const *arg, int *force)
{
    if (*force == 1)
        return 2;
    if (strings_equal(arg, "--")) {
        *force = 1;
        return 1;
    }
    if (arg[0] == '-' && arg[1] != '\0')
        return 0;
    return 2;
}

static int parse_all(int argc, char **argv, head_options_t *options,
    char **tmp)
{
    int i = 1;
    int f = 0;
    int force = 0;
    int status = 0;

    while (i < argc) {
        status = get_status(argv[i], &force);
        if (status == 0)
            status = parse_arg_type(argc, argv, &i, options);
        if (status == -1)
            return -1;
        if (status == 2) {
            tmp[f] = argv[i];
            f++;
        }
        i++;
    }
    return f;
}

int parse_options(int argc, char **argv, head_options_t *options)
{
    char **tmp = malloc(sizeof(char *) * argc);
    int fc = 0;
    int i = 0;

    if (!tmp)
        return -1;
    fc = parse_all(argc, argv, options, tmp);
    if (fc == -1) {
        free(tmp);
        return -1;
    }
    while (i < fc) {
        argv[argc - fc + i] = tmp[i];
        i++;
    }
    options->files = &argv[argc - fc];
    options->file_count = fc;
    free(tmp);
    return 0;
}
