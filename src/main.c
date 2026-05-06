#include "shell.h"

Job jobs[MAX_JOBS];
int job_count = 0;
History history = {.count = 0, .current = 0};
volatile sig_atomic_t sigint_received = 0;

void init_shell(void) {
    signal(SIGINT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);
    signal(SIGCHLD, SIG_DFL);

    setenv("PS1", "ShellX $ ", 1);
    chdir(getenv("HOME") ? getenv("HOME") : "/");
}

void run_loop(void) {
    char *line;

    while (1) {
        if (sigint_received) {
            sigint_received = 0;
            continue;
        }

        char cwd[MAX_LINE];
        getcwd(cwd, sizeof(cwd));
        printf("\033[1;36m%s\033[0m \033[1;32m$\033[0m ", cwd);
        fflush(stdout);

        line = read_line();
        if (line == NULL) {
            printf("exit\n");
            break;
        }

        if (strlen(line) == 0) {
            free(line);
            continue;
        }

        add_to_history(line);

        Command *cmd = parse_command(line);
        if (cmd && cmd->arg_count > 0) {
            if (is_builtin(cmd)) {
                execute_command(cmd);
            } else {
                pid_t pid = fork();
                if (pid == 0) {
                    signal(SIGINT, SIG_DFL);
                    signal(SIGTSTP, SIG_DFL);
                    execute_command(cmd);
                    exit(1);
                } else {
                    if (!cmd->is_background) {
                        int status;
                        waitpid(pid, &status, WUNTRACED);
                        if (WIFSTOPPED(status)) {
                            add_job(pid, cmd->args[0], STOPPED, 1);
                        }
                    } else {
                        add_job(pid, cmd->args[0], RUNNING, 1);
                    }
                }
            }
        }

        free_command(cmd);
        free(line);
    }
}

char *read_line(void) {
    int bufsize = MAX_LINE;
    int position = 0;
    char *buffer = malloc(bufsize);
    int c;

    if (!buffer) {
        fprintf(stderr, "allocation error\n");
        return NULL;
    }

    while (1) {
        c = getchar();
        if (c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else if (c == 4) {
            free(buffer);
            return NULL;
        } else {
            buffer[position] = c;
            position++;
        }

        if (position >= bufsize) {
            bufsize += MAX_LINE;
            buffer = realloc(buffer, bufsize);
            if (!buffer) {
                fprintf(stderr, "allocation error\n");
                return NULL;
            }
        }
    }
}

int main(int argc, char **argv) {
    init_shell();
    printf("ShellX - A minimal Unix shell\n");
    printf("Type 'exit' to quit\n\n");
    run_loop();
    return 0;
}