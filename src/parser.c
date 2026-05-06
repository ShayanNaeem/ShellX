#include "shell.h"

static char *skip_whitespace(char *str) {
    while (*str && (*str == ' ' || *str == '\t')) str++;
    return str;
}

static char *extract_token(char **rest) {
    char *start = skip_whitespace(*rest);
    if (!*start || *start == '\n') {
        *rest = start;
        return NULL;
    }

    int in_quote = 0;
    char quote_char = 0;
    char *token = malloc(MAX_LINE);
    int len = 0;

    while (*start) {
        if (!in_quote && (*start == '"' || *start == '\'')) {
            in_quote = 1;
            quote_char = *start;
            start++;
            continue;
        }

        if (in_quote && *start == quote_char) {
            in_quote = 0;
            quote_char = 0;
            start++;
            continue;
        }

        if (!in_quote && (*start == ' ' || *start == '\t' || *start == '\n' ||
            *start == '<' || *start == '>' || *start == '|' || *start == '&')) {
            break;
        }

        token[len++] = *start++;
    }

    token[len] = '\0';
    *rest = start;
    return token;
}

Command *parse_command(char *line) {
    Command *cmd = calloc(1, sizeof(Command));
    if (!cmd) return NULL;

    cmd->arg_count = 0;
    cmd->redirect_in = NONE;
    cmd->redirect_out = NONE;
    cmd->is_background = 0;
    cmd->redirect_file_in = NULL;
    cmd->redirect_file_out = NULL;

    char *ptr = line;
    char *token;

    while ((token = extract_token(&ptr)) != NULL) {
        if (strcmp(token, "&") == 0) {
            cmd->is_background = 1;
            free(token);
            break;
        }

        if (strcmp(token, "<") == 0) {
            free(token);
            token = extract_token(&ptr);
            if (token) {
                cmd->redirect_in = IN_REDIRECT;
                cmd->redirect_file_in = token;
                continue;
            }
        }

        if (strcmp(token, ">") == 0) {
            free(token);
            token = extract_token(&ptr);
            if (token) {
                cmd->redirect_out = OUT_REDIRECT;
                cmd->redirect_file_out = token;
                continue;
            }
        }

        if (strcmp(token, ">>") == 0) {
            free(token);
            token = extract_token(&ptr);
            if (token) {
                cmd->redirect_out = APPEND_REDIRECT;
                cmd->redirect_file_out = token;
                continue;
            }
        }

        if (strcmp(token, "|") == 0) {
            free(token);
            break;
        }

        if (cmd->arg_count < MAX_ARGS - 1) {
            cmd->args[cmd->arg_count++] = token;
        } else {
            free(token);
        }
    }

    cmd->args[cmd->arg_count] = NULL;
    return cmd;
}

void free_command(Command *cmd) {
    if (!cmd) return;
    for (int i = 0; i < cmd->arg_count; i++) {
        free(cmd->args[i]);
    }
    free(cmd->redirect_file_in);
    free(cmd->redirect_file_out);
    free(cmd);
}

void free_commands(Command **cmds, int count) {
    for (int i = 0; i < count; i++) {
        if (cmds[i]) free_command(cmds[i]);
    }
    free(cmds);
}