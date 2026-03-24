/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** my_utils
*/

#include "minishell.h"

int my_strncmp(char const *s1, char const *s2, int n)
{
    int i = 0;

    if (n == 0)
        return (0);
    while (i < n && s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i])
            return (s1[i] - s2[i]);
        i++;
    }
    if (i == n)
        return (0);
    return (s1[i] - s2[i]);
}

char *my_strdup(char const *src)
{
    int i = 0;
    int len = 0;
    char *dest;

    if (src == NULL)
        return (NULL);
    while (src[len] != '\0')
        len++;
    dest = malloc(sizeof(char) * (len + 1));
    if (dest == NULL)
        return (NULL);
    while (i < len) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return (dest);
}

int my_strlen(char const *str)
{
    int i = 0;

    while (str[i] != '\0')
        i++;
    return (i);
}

int my_strcmp(const char *s1, const char *s2)
{
    int i = 0;

    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return s1[i] - s2[i];
        }
        i++;
    }
    return s1[i] - s2[i];
}

void my_putstr(char const *str)
{
    int i = 0;

    if (str == 0)
        return;
    while (str[i] != '\0') {
        write(1, &str[i], 1);
        i++;
    }
}
