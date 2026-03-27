/*
** EPITECH PROJECT, 2026
** minishell2
** File description:
** my_utils3
*/

#include "minishell.h"

int count_cmds(char **commands)
{
    int i = 0;

    while (commands[i] != NULL)
        i++;
    return i;
}

void free_pipes(int **pipes, int n_cmds)
{
    int i = 0;

    while (i < n_cmds - 1) {
        free(pipes[i]);
        i++;
    }
    free(pipes);
}
