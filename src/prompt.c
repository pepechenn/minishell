/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** prompt
*/

#include <stdio.h>
#include "minishell.h"

void display_prompt(void)
{
    write(1, "$> ", 3);
}

char *read_command(void)
{
    char *line = NULL;
    size_t len = 0;
    ssize_t read_size;

    read_size = getline(&line, &len, stdin);
    if (read_size == -1) {
        free(line);
        return NULL;
    }
    if (read_size > 0 && line[read_size - 1] == '\n')
        line[read_size - 1] = '\0';
    return line;
}
