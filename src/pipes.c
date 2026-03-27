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

static int **create_pipes(int n_cmds)
{
    int **pipes = NULL;
    int i = 0;

    pipes = malloc(sizeof(int *) * (n_cmds - 1));
    if (pipes == NULL)
        return NULL;
    while (i < n_cmds - 1) {
        pipes[i] = malloc(sizeof(int) * 2);
        if (pipes[i] == NULL)
            return NULL;
        pipe(pipes[i]);
        i++;
    }
    return pipes;
}

static void setup_redirections(int **pipes, int i, int n_cmds)
{
    if (i > 0)
        dup2(pipes[i - 1][0], STDIN_FILENO);
    if (i < n_cmds - 1)
        dup2(pipes[i][1], STDOUT_FILENO);
}

static void close_all_pipes(int **pipes, int n_cmds)
{
    int i = 0;

    while (i < n_cmds - 1) {
        close(pipes[i][0]);
        close(pipes[i][1]);
        i++;
    }
}

static void wait_all_children(int n_cmds)
{
    int i = 0;

    while (i < n_cmds) {
        wait(NULL);
        i++;
    }
}

static void execute_pipe_multiple(char **commands, char **env, int n_cmds)
{
    int **pipes = create_pipes(n_cmds);
    pid_t pid;
    int i = 0;

    while (i < n_cmds) {
        pid = fork();
        if (pid == 0) {
            setup_redirections(pipes, i, n_cmds);
            close_all_pipes(pipes, n_cmds);
            execute_in_child(commands[i], env);
        }
        i++;
    }
    close_all_pipes(pipes, n_cmds);
    wait_all_children(n_cmds);
    free_pipes(pipes, n_cmds);
}

void execute_pipeline(char **commands, char **env)
{
    int n_cmds = count_cmds(commands);

    if (n_cmds == 2)
        execute_pipe_simple(commands[0], commands[1], env);
    else if (n_cmds > 2)
        execute_pipe_multiple(commands, env, n_cmds);
}
