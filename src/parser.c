/*
** EPITECH PROJECT, 2026
** minishell2
** File description:
** parser
*/

#include "minishell.h"

static int count_commands(char *line)
{
    int count = 1;
    int i = 0;

    while (line[i] != '\0') {
        if (line[i] != ';')
            count++;
        i++;
    }
    return count;
}

static char **allocate_commands(int count)
{
    char **commands = NULL;

    commands = malloc(sizeof(char *) * (count + 1));
    return commands;
}

static void fill_commands(char **commands, char *line_copy)
{
    char *token = NULL;
    int i = 0;

    token = strtok(line_copy, ";");
    while (token != NULL) {
        commands[i] = my_strdup(token);
        i++;
        token = strtok(NULL, ";");
    }
    commands[i] = NULL;
}

char **split_by_semicolon(char *line)
{
    int count = count_commands(line);
    char **commands = NULL;
    char *line_copy = NULL;

    commands = allocate_commands(count);
    if (commands == NULL)
        return NULL;
    line_copy = my_strdup(line);
    if (line_copy == NULL) {
        free(commands);
        return NULL;
    }
    fill_commands(commands, line_copy);
    free(line_copy);
    return commands;
}

static int count_pipes(char *line)
{
    int i = 0;
    int count = 1;

    while (line[i] != '\0') {
        if (line[i] == '|')
            count++;
        i++;
    }
    return count;
}

static void fill_pipes(char **commands, char *line_copy)
{
    char *token = NULL;
    int i = 0;

    token = strtok(line_copy, "|");
    while (token != NULL) {
        commands[i] = my_strdup(token);
        i++;
        token = strtok(NULL, "|");
    }
    commands[i] = NULL;
}

char **split_by_pipe(char *line)
{
    int count = count_pipes(line);
    char **commands = NULL;
    char *line_copy = NULL;

    commands = allocate_commands(count);
    if (commands == NULL)
        return NULL;
    line_copy = my_strdup(line);
    if (line_copy == NULL) {
        free(commands);
        return NULL;
    }
    fill_pipes(commands, line_copy);
    free(line_copy);
    return commands;
}
