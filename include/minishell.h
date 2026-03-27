/*
** EPITECH PROJECT, 2026
** minishell
** File description:
** minishell
*/

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#ifndef INCLUDED_MINISHELL_H
    #define INCLUDED_MINISHELL_H

typedef struct env_s {
    char *key;
    char *value;
    struct env_s *next;
} env_t;

typedef struct builtin_s {
    char *name;
    int (*function)(char **, char **, env_t **);
} builtin_t;

typedef struct redirect_s {
    char *cmd;
    char *file;
} redirect_t;

void display_prompt(void);
char *read_command(void);
char **parse_command(char *line);
void free_array(char **array);
int count_words(char *str);
char *find_command_path(char **env, char *cmd);
int execute_command(char **args, char **env);
int my_strncmp(char const *s1, char const *s2, int n);
char *my_strdup(char const *src);
int my_strlen(char const *str);
char *build_path(char *dir, char *cmd);
int is_builtin(char *cmd);
int my_strcmp(const char *s1, const char *s2);
int builtin_exit(char **args, char **env, env_t **env_list);
int builtin_env(char **args, char **env, env_t **env_list);
int builtin_cd(char **args, char **env, env_t **env_list);
int builtin_setenv(char **args, char **env, env_t **env_list);
int builtin_unsetenv(char **args, char **env, env_t **env_list);
int execute_builtin(char **args, char **env_array, env_t **env_list);
void my_putstr(char const *str);
char *get_home(char **env);
char *my_strchr(const char *str, int c);
char *my_strncpy(char *dest, char *src, int n);
int count_nodes(env_t *head);
char **list_to_array(env_t *head);
char *my_strcpy(char *dest, char *src);
char *my_strcat(char *dest, char *src);
env_t *env_constructor(char **env);
env_t *find_node(env_t *head, char *name);
void add_node(env_t **head, char *name, char *value);
void remove_node(env_t **head, char *name);
int my_atoi(char const *str);
char *get_cd_path(char **args, env_t *env_list);
void update_env_pwd(env_t **env_list, char *old_dir);
char **split_by_semicolon(char *line);
char **split_by_pipe(char *line);
void execute_pipeline(char **commands, char **env);
int count_cmds(char **commands);
void free_pipes(int **pipes, int n_cmds);
int has_output_redirect(char *line);
void execute_with_output_redirect(char *line, char **env);
int handle_redirections(char *line, env_t **env_list);

#endif
