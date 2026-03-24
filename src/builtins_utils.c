/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** builtins_utils
*/

#include "minishell.h"

const builtin_t builtins[] = {
    {"exit", &builtin_exit},
    {"env", &builtin_env},
    {"cd", &builtin_cd},
    {"setenv", &builtin_setenv},
    {"unsetenv", &builtin_unsetenv},
    {NULL, NULL},
};

int is_builtin(char *cmd)
{
    int i = 0;

    while (builtins[i].name != NULL) {
        if (my_strcmp(cmd, builtins[i].name) == 0)
            return 1;
        i++;
    }
    return 0;
}

int execute_builtin(char **args, char **env_array, env_t **env_list)
{
    int i = 0;

    while (builtins[i].name != NULL) {
        if (my_strcmp(args[0], builtins[i].name) == 0)
            return builtins[i].function(args, env_array, env_list);
        i++;
    }
    return 0;
}

char *get_cd_path(char **args, env_t *env_list)
{
    env_t *node = NULL;

    if (args[1] == NULL) {
        node = find_node(env_list, "HOME");
        if (node != NULL)
            return node->value;
        return NULL;
    }
    if (my_strcmp(args[1], "-") == 0) {
        node = find_node(env_list, "OLDPWD");
        if (node != NULL)
            return node->value;
        return NULL;
    }
    return args[1];
}

void update_env_pwd(env_t **env_list, char *old_dir)
{
    char new_dir[1024];
    env_t *oldpwd = NULL;
    env_t *pwd = NULL;

    if (getcwd(new_dir, sizeof(new_dir)) == NULL)
        return;
    oldpwd = find_node(*env_list, "OLDPWD");
    if (oldpwd != NULL) {
        free(oldpwd->value);
        oldpwd->value = my_strdup(old_dir);
    }
    pwd = find_node(*env_list, "PWD");
    if (pwd != NULL) {
        free(pwd->value);
        pwd->value = my_strdup(new_dir);
    }
}
