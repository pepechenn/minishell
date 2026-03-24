/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** builtins
*/

#include <stdio.h>
#include "minishell.h"

int builtin_exit(char **args, char **env, env_t **env_list)
{
    (void) env;
    (void) env_list;
    if (args[1] != NULL)
        exit(my_atoi(args[1]));
    exit(0);
}

int builtin_env(char **args, char **env, env_t **env_list)
{
    int i = 0;

    (void) args;
    (void) env_list;
    for (i = 0; env[i] != NULL; i++) {
        my_putstr(env[i]);
        my_putstr("\n");
    }
    return 0;
}

int builtin_cd(char **args, char **env_array, env_t **env_list)
{
    char *path = NULL;
    char old_dir[1024];
    int result = 0;

    (void) env_array;
    if (getcwd(old_dir, sizeof(old_dir)) == NULL)
        return 1;
    path = get_cd_path(args, *env_list);
    if (path == NULL) {
        write(2, "cd: No such directory\n", 22);
        return 1;
    }
    result = chdir(path);
    if (result == -1) {
        perror(path);
        return 1;
    }
    update_env_pwd(env_list, old_dir);
    return 0;
}

int builtin_setenv(char **args, char **env, env_t **env_list)
{
    env_t *node = NULL;

    (void) env;
    if (args[1] == NULL || args[2] == NULL) {
        my_putstr("setenv: Too few arguments\n");
        return 1;
    }
    node = find_node(*env_list, args[1]);
    if (node != NULL) {
        free(node->value);
        node->value = my_strdup(args[2]);
    } else {
        add_node(env_list, args[1], args[2]);
    }
    return 0;
}

int builtin_unsetenv(char **args, char **env, env_t **env_list)
{
    (void) env;
    if (args[1] == NULL) {
        my_putstr("unsetenv: Too few arguments\n");
        return 1;
    }
    remove_node(env_list, args[1]);
    return 0;
}
