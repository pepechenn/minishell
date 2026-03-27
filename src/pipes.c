/*
** EPITECH PROJECT, 2026
** minishell2
** File description:
** pipes
*/

#include "minishell.h"

static void execute_in_child(char *cmd, char **env)
{
    char **args = NULL;
    char *cmd_path = NULL;

    args = parse_command(cmd);
    if (args == NULL)
        exit(1);
    cmd_path = find_command_path(env, args[0]);
    if (cmd_path == NULL) {
        write(2, args[0], my_strlen(args[0]));
        write(2, ": Command not found.\n", 21);
        free_array(args);
        exit(1);
    }
    execve(cmd_path, args, env);
    exit(84);
}

static void fork_first_child(int *pipefd, char *cmd, char **env)
{
    pid_t pid;

    pid = fork();
    if (pid == 0) {
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]);
        close(pipefd[1]);
        execute_in_child(cmd, env);
    }
}

static void fork_second_child(int *pipefd, char *cmd, char **env)
{
    pid_t pid;

    pid = fork();
    if (pid == 0) {
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        close(pipefd[1]);
        execute_in_child(cmd, env);
    }
}

static void execute_pipe_simple(char *cmd1, char *cmd2, char **env)
{
    int pipefd[2];

    pipe(pipefd);
    fork_first_child(pipefd, cmd1, env);
    fork_second_child(pipefd, cmd2, env);
    close(pipefd[0]);
    close(pipefd[1]);
    wait(NULL);
    wait(NULL);
}

void execute_pipeline(char **commands, char **env)
{
    if (commands[0] != NULL && commands[1] != NULL && commands[2] == NULL)
        execute_pipe_simple(commands[0], commands[1], env);
}
