/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** my_utils2
*/

#include "minishell.h"

char *my_strchr(const char *str, int c)
{
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] == c)
            return (char *) &str[i];
        i++;
    }
    if (c == '\0')
        return (char *) &str[i];
    return NULL;
}

char *my_strncpy(char *dest, char *src, int n)
{
    int i = 0;

    while (i < n && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    while (i < n) {
        dest[i] = '\0';
        i++;
    }
    return dest;
}

char *my_strcpy(char *dest, char *src)
{
    int i = 0;

    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}

char *my_strcat(char *dest, char *src)
{
    int i = 0;
    int j = 0;

    while (dest[i] != '\0')
        i++;
    while (src[j] != '\0') {
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
    return dest;
}

int my_atoi(char const *str)
{
    int i = 0;
    int result = 0;
    int sign = 1;

    while (str[i] == ' ' || str[i] == '\t')
        i++;
    if (str[i] == '-') {
        sign = -1;
        i++;
    } else if (str[i] == '+') {
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result * sign;
}
