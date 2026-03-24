/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** env_list
*/

#include "minishell.h"

env_t *create_node(char *env_str)
{
    env_t *node = NULL;
    char *sep = NULL;
    int name_len = 0;

    node = malloc(sizeof(env_t));
    if (node == NULL)
        return NULL;
    sep = my_strchr(env_str, '=');
    name_len = sep - env_str;
    node->key = malloc(name_len + 1);
    my_strncpy(node->key, env_str, name_len);
    node->key[name_len] = '\0';
    node->value = my_strdup(sep + 1);
    node->next = NULL;
    return node;
}

env_t *env_constructor(char **env)
{
    env_t *head = NULL;
    env_t *current = NULL;
    env_t *node = NULL;
    int i = 0;

    while (env[i] != NULL) {
        node = create_node(env[i]);
        if (head == NULL) {
            head = node;
            current = head;
        } else {
            current->next = node;
            current = current->next;
        }
        i++;
    }
    return head;
}

int count_nodes(env_t *head)
{
    int count = 0;
    env_t *current = head;

    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

char **list_to_array(env_t *head)
{
    int count = count_nodes(head);
    char **env = NULL;
    env_t *current = head;
    int i = 0;
    int len;

    env = malloc(sizeof(char *) * (count + 1));
    if (env == NULL)
        return NULL;
    while (current != NULL) {
        len = my_strlen(current->key) + my_strlen(current->value) + 2;
        env[i] = malloc(len);
        my_strcpy(env[i], current->key);
        my_strcat(env[i], "=");
        my_strcat(env[i], current->value);
        i++;
        current = current->next;
    }
    env[i] = NULL;
    return env;
}
