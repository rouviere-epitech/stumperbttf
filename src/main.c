/*
** EPITECH PROJECT, 2026
** Head
** File description:
** Entry point of the head stumper.
*/

#include "my.h"

head_options_t *options_fill(void)
{
    head_options_t *head_options = malloc(sizeof(head_options_t));

    if (!head_options)
        return NULL;
    head_options->mode = HEAD_LINES;
    head_options->header_mode = HEAD_HEADER_AUTO;
    head_options->count = DEFAULT_COUNT;
    head_options->files = NULL;
    head_options->file_count = 0;
    return head_options;
}

void free_options(head_options_t *options)
{
    if (!options)
        return;
    free(options);
}

int main(int argc, char **argv)
{
    head_options_t *head_options = NULL;
    int status = 0;

    head_options = options_fill();
    if (!head_options)
        return ERROR;
    status = parse_options(argc, argv, head_options);
    if (status == -1) {
        free_options(head_options);
        return INVALID;
    }
    status = process_inputs(head_options);
    if (status == -1) {
        free_options(head_options);
        return INVALID;
    }
    free_options(head_options);
    return status;
}
