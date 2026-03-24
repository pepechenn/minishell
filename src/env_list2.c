/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** env_list2
*/

#include "minishell.h"

env_t *find_node(env_t *head, char *name)
{
    env_t *current = head;

    while (current != NULL) {
        if (my_strcmp(current->key, name) == 0)
            return current;
        current = current->next;
    }
    return NULL;
}

void add_node(env_t **head, char *name, char *value)
{
    env_t *new_node = NULL;
    env_t *current = *head;

    new_node = malloc(sizeof(env_t));
    new_node->key = my_strdup(name);
    new_node->value = my_strdup(value);
    new_node->next = NULL;
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    while (current->next != NULL)
        current = current->next;
    current->next = new_node;
}

void free_node(env_t **head, env_t *current, env_t *prev)
{
    if (prev == NULL)
        *head = current->next;
    else
        prev->next = current->next;
    free(current->key);
    free(current->value);
    free(current);
}

void remove_node(env_t **head, char *name)
{
    env_t *current = *head;
    env_t *prev = NULL;

    while (current != NULL) {
        if (my_strcmp(current->key, name) == 0) {
            free_node(head, current, prev);
            return;
        }
        prev = current;
        current = current->next;
    }
}
