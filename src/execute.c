/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** execute
*/

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "minishell.h"

char *get_path(char **env)
{
    int i = 0;

    while (env[i] != NULL) {
        if (my_strncmp(env[i], "PATH=", 5) == 0)
            return env[i] + 5;
        i++;
    }
    return NULL;
}

char *build_path(char *dir, char *cmd)
{
    char *path = NULL;
    int len = my_strlen(dir) + my_strlen(cmd) + 2;

    path = malloc(len);
    if (path == NULL) {
        return NULL;
    }
    my_strcpy(path, dir);
    my_strcat(path, "/");
    my_strcat(path, cmd);
    return path;
}

static char *check_path(char *dir, char *cmd, char *path_copy)
{
    char *full_path = NULL;

    full_path = build_path(dir, cmd);
    if (access(full_path, X_OK) == 0) {
        free(path_copy);
        return full_path;
    }
    free(full_path);
    return NULL;
}

char *find_command_path(char **env, char *cmd)
{
    char *path = get_path(env);
    char *path_copy = NULL;
    char *dir = NULL;
    char *result = NULL;

    if (path == NULL)
        return NULL;
    path_copy = my_strdup(path);
    if (path_copy == NULL)
        return NULL;
    dir = strtok(path_copy, ":");
    while (dir != NULL) {
        result = check_path(dir, cmd, path_copy);
        if (result != NULL)
            return result;
        dir = strtok(NULL, ":");
    }
    free(path_copy);
    return NULL;
}

static void execute_child(char *cmd_path, char **args, char **env)
{
    execve(cmd_path, args, env);
    exit(84);
}

int execute_command(char **args, char **env)
{
    pid_t pid;
    int status;
    char *cmd_path = find_command_path(env, args[0]);

    if (cmd_path == NULL) {
        write(2, args[0], my_strlen(args[0]));
        write(2, ": Command not found.\n", 21);
        return 1;
    }
    pid = fork();
    if (pid == 0)
        execute_child(cmd_path, args, env);
    waitpid(pid, &status, 0);
    free(cmd_path);
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    return 0;
}

char *get_home(char **env)
{
    int i = 0;

    while (env[i] != NULL) {
        if (my_strncmp(env[i], "HOME=", 5) == 0)
            return env[i] + 5;
        i++;
    }
    return NULL;
}
