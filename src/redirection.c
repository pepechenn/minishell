/*
** EPITECH PROJECT, 2026
** minishell2
** File description:
** redirection
*/

#include "minishell.h"

int has_output_redirect(char *line)
{
    int i = 0;

    while (line[i] != '\0') {
        if (line[i] == '>' && line[i + 1] != '>')
            return 1;
        i++;
    }
    return 0;
}

static char *trim_spaces(char *str)
{
    while (*str == ' ' || *str == '\t')
        str++;
    return str;
}

redirect_t *parse_output_redirect(char *line)
{
    redirect_t *redir = NULL;
    char *sep = NULL;
    int cmd_len = 0;

    redir = malloc(sizeof(redirect_t));
    if (redir == NULL)
        return NULL;
    sep = my_strchr(line, '>');
    cmd_len = sep - line;
    redir->cmd = malloc(cmd_len + 1);
    my_strncpy(redir->cmd, line, cmd_len);
    redir->cmd[cmd_len] = '\0';
    redir->file = my_strdup(trim_spaces(sep + 1));
    return redir;
}

int apply_output_redirect(char *file)
{
    int fd;

    fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror(file);
        return -1;
    }
    dup2(fd, STDOUT_FILENO);
    close(fd);
    return 0;
}

int handle_redirections(char *line, env_t **env_list)
{
    char **env_array = NULL;

    if (has_output_redirect(line)) {
        env_array = list_to_array(*env_list);
        execute_with_output_redirect(line, env_array);
        free_array(env_array);
        return 1;
    }
    return 0;
}

void execute_with_output_redirect(char *line, char **env)
{
    redirect_t *redir = NULL;
    char **args = NULL;
    char *cmd_path = NULL;
    pid_t pid;

    redir = parse_output_redirect(line);
    args = parse_command(redir->cmd);
    cmd_path = find_command_path(env, args[0]);
    pid = fork();
    if (pid == 0) {
        apply_output_redirect(redir->file);
        execve(cmd_path, args, env);
        exit(84);
    }
    wait(NULL);
    free(redir->cmd);
    free(redir->file);
    free(redir);
    free(cmd_path);
    free_array(args);
}
