#include "shell.h"

int is_builtin(Command *cmd) {
    if (!cmd || cmd->arg_count == 0) return 0;
    char *name = cmd->args[0];
    return (
        strcmp(name, "cd") == 0 ||
        strcmp(name, "pwd") == 0 ||
        strcmp(name, "echo") == 0 ||
        strcmp(name, "exit") == 0 ||
        strcmp(name, "jobs") == 0 ||
        strcmp(name, "fg") == 0 ||
        strcmp(name, "bg") == 0 ||
        strcmp(name, "kill") == 0 ||
        strcmp(name, "set") == 0 ||
        strcmp(name, "unset") == 0 ||
        strcmp(name, "export") == 0 ||
        strcmp(name, "history") == 0
    );
}

void execute_command(Command *cmd) {
    if (!cmd || cmd->arg_count == 0) return;

    char *cmd_name = cmd->args[0];

    if (cmd->redirect_in != NONE && cmd->redirect_file_in) {
        int fd = open(cmd->redirect_file_in, O_RDONLY);
        if (fd < 0) {
            perror("open");
            return;
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }

    if (cmd->redirect_out == OUT_REDIRECT && cmd->redirect_file_out) {
        int fd = open(cmd->redirect_file_out, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            perror("open");
            return;
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    } else if (cmd->redirect_out == APPEND_REDIRECT && cmd->redirect_file_out) {
        int fd = open(cmd->redirect_file_out, O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (fd < 0) {
            perror("open");
            return;
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }

    if (strcmp(cmd_name, "cd") == 0) builtin_cd(cmd);
    else if (strcmp(cmd_name, "pwd") == 0) builtin_pwd(cmd);
    else if (strcmp(cmd_name, "echo") == 0) builtin_echo(cmd);
    else if (strcmp(cmd_name, "exit") == 0) builtin_exit(cmd);
    else if (strcmp(cmd_name, "jobs") == 0) builtin_jobs(cmd);
    else if (strcmp(cmd_name, "fg") == 0) builtin_fg(cmd);
    else if (strcmp(cmd_name, "bg") == 0) builtin_bg(cmd);
    else if (strcmp(cmd_name, "kill") == 0) builtin_kill(cmd);
    else if (strcmp(cmd_name, "set") == 0) builtin_set(cmd);
    else if (strcmp(cmd_name, "unset") == 0) builtin_unset(cmd);
    else if (strcmp(cmd_name, "export") == 0) builtin_export(cmd);
    else if (strcmp(cmd_name, "history") == 0) builtin_history(cmd);
    else execvp(cmd_name, cmd->args);
}