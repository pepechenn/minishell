/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** utils
*/

#include "minishell.h"

static void skip_spaces(char *str, int *i)
{
    while (str[*i] == ' ' || str[*i] == '\t')
        (*i)++;
}

static void skip_word(char *str, int *i)
{
    while (str[*i] != '\0' && str[*i] != ' ' && str[*i] != '\t')
        (*i)++;
}

int count_words(char *str)
{
    int count = 0;
    int i = 0;

    while (str[i] != '\0') {
        skip_spaces(str, &i);
        if (str[i] != '\0') {
            count++;
            skip_word(str, &i);
        }
    }
    return count;
}

char **parse_command(char *line)
{
    int word_count;
    char **args;
    char *tokens;
    int i = 0;

    word_count = count_words(line);
    if (word_count == 0)
        return NULL;
    args = malloc(sizeof(char *) * (word_count + 1));
    if (args == NULL)
        return NULL;
    tokens = strtok(line, " \t");
    while (tokens != NULL) {
        args[i] = my_strdup(tokens);
        i++;
        tokens = strtok(NULL, " \t");
    }
    args[i] = NULL;
    return args;
}

void free_array(char **array)
{
    if (array == NULL) {
        return;
    }
    for (int i = 0; array[i] != NULL; i++)
        free(array[i]);
    free(array);
}
