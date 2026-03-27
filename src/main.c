/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** main
*/

#include "minishell.h"

static void execute_single_command(char *cmd, env_t **env_list)
{
    char **args = NULL;
    char **env_array = NULL;

    args = parse_command(cmd);
    if (args != NULL) {
        env_array = list_to_array(*env_list);
        if (is_builtin(args[0]))
            execute_builtin(args, env_array, env_list);
        else
            execute_command(args, env_array);
        free_array(env_array);
        free_array(args);
    }
}

static void handle_semicolons(char *line, env_t **env_list)
{
    char **commands = NULL;
    int i = 0;

    commands = split_by_semicolon(line);
    if (commands == NULL)
        return;
    while (commands[i] != NULL) {
        execute_single_command(commands[i], env_list);
        i++;
    }
    free_array(commands);
}

static void handle_pipes(char *line, env_t **env_list)
{
    char **commands = NULL;
    char **env_array = NULL;

    commands = split_by_pipe(line);
    if (commands == NULL)
        return;
    env_array = list_to_array(*env_list);
    execute_pipeline(commands, env_array);
    free_array(env_array);
    free_array(commands);
}

static int has_semicolon(char *line)
{
    int i = 0;

    while (line[i] != '\0') {
        if (line[i] == ';')
            return 1;
        i++;
    }
    return 0;
}

static int has_pipe(char *line)
{
    int i = 0;

    while (line[i] != '\0') {
        if (line[i] == '|')
            return 1;
        i++;
    }
    return 0;
}

void execute_args(char **args, char **env_array, env_t **env_list)
{
    if (is_builtin(args[0]))
        execute_builtin(args, env_array, env_list);
    else
        execute_command(args, env_array);
}

void process_command(char **args, env_t *env_list)
{
    char **env_array = NULL;

    env_array = list_to_array(env_list);
    execute_args(args, env_array, &env_list);
    free_array(env_array);
    free_array(args);
}

static void process_line(char *line, env_t **env_list)
{
    char **env_array = NULL;

    if (has_output_redirect(line)) {
        env_array = list_to_array(*env_list);
        execute_with_output_redirect(line, env_array);
        free_array(env_array);
    } else if (has_pipe(line)) {
        handle_pipes(line, env_list);
    } else if (has_semicolon(line)) {
        handle_semicolons(line, env_list);
    } else {
        execute_single_command(line, env_list);
    }
}

static void shell_loop(env_t *env_list)
{
    char *line = NULL;

    while (1) {
        display_prompt();
        line = read_command();
        if (line == NULL)
            break;
        process_line(line, &env_list);
        free(line);
    }
}

int main(int ac, char **av, char **env)
{
    env_t *env_list = NULL;

    (void) ac;
    (void) av;
    env_list = env_constructor(env);
    shell_loop(env_list);
    write(1, "\n", 1);
    return 0;
}
