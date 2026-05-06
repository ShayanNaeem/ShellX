#include "shell.h"

int builtin_cd(Command *cmd) {
    char *path = cmd->arg_count > 1 ? cmd->args[1] : getenv("HOME");
    if (!path) path = "/";

    if (chdir(path) != 0) {
        perror("cd");
        return -1;
    }
    return 0;
}

int builtin_pwd(Command *cmd) {
    char cwd[MAX_LINE];
    if (getcwd(cwd, sizeof(cwd))) {
        printf("%s\n", cwd);
    } else {
        perror("pwd");
    }
    return 0;
}

int builtin_echo(Command *cmd) {
    for (int i = 1; i < cmd->arg_count; i++) {
        if (i > 1) printf(" ");
        if (cmd->args[i][0] == '$') {
            char *env = getenv(cmd->args[i] + 1);
            printf("%s", env ? env : "");
        } else {
            printf("%s", cmd->args[i]);
        }
    }
    printf("\n");
    return 0;
}

int builtin_exit(Command *cmd) {
    exit(0);
    return 0;
}

int builtin_jobs(Command *cmd) {
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid > 0) {
            char *state_str;
            switch (jobs[i].state) {
                case RUNNING: state_str = "Running"; break;
                case STOPPED: state_str = "Stopped"; break;
                case DONE: state_str = "Done"; break;
                case TERMINATED: state_str = "Terminated"; break;
                default: state_str = "Unknown";
            }
            printf("[%d] %s\t%s %s\n", jobs[i].job_id, state_str,
                   jobs[i].is_background ? "&" : "", jobs[i].command);
        }
    }
    return 0;
}

int builtin_fg(Command *cmd) {
    if (cmd->arg_count < 2) {
        fprintf(stderr, "fg: job id required\n");
        return -1;
    }

    int job_id = atoi(cmd->args[1]);
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].job_id == job_id && jobs[i].state == STOPPED) {
            kill(jobs[i].pid, SIGCONT);
            jobs[i].state = RUNNING;
            jobs[i].is_background = 0;
            waitpid(jobs[i].pid, NULL, WUNTRACED);
            return 0;
        }
    }
    fprintf(stderr, "fg: no such job\n");
    return -1;
}

int builtin_bg(Command *cmd) {
    if (cmd->arg_count < 2) {
        fprintf(stderr, "bg: job id required\n");
        return -1;
    }

    int job_id = atoi(cmd->args[1]);
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].job_id == job_id && jobs[i].state == STOPPED) {
            kill(jobs[i].pid, SIGCONT);
            jobs[i].state = RUNNING;
            printf("[%d] %s &\n", jobs[i].job_id, jobs[i].command);
            return 0;
        }
    }
    fprintf(stderr, "bg: no such job\n");
    return -1;
}

int builtin_kill(Command *cmd) {
    if (cmd->arg_count < 2) {
        fprintf(stderr, "kill: pid required\n");
        return -1;
    }

    pid_t pid = atoi(cmd->args[1]);
    if (kill(pid, SIGTERM) != 0) {
        perror("kill");
        return -1;
    }
    return 0;
}

int builtin_set(Command *cmd) {
    if (cmd->arg_count < 2) {
        extern char **environ;
        for (char **env = environ; *env; env++) {
            printf("%s\n", *env);
        }
        return 0;
    }

    for (int i = 1; i < cmd->arg_count; i++) {
        char *eq = strchr(cmd->args[i], '=');
        if (eq) {
            *eq = '\0';
            setenv(cmd->args[i], eq + 1, 1);
        }
    }
    return 0;
}

int builtin_unset(Command *cmd) {
    if (cmd->arg_count < 2) {
        fprintf(stderr, "unset: variable name required\n");
        return -1;
    }

    unsetenv(cmd->args[1]);
    return 0;
}

int builtin_export(Command *cmd) {
    if (cmd->arg_count < 2) {
        fprintf(stderr, "export: variable required\n");
        return -1;
    }

    char *eq = strchr(cmd->args[1], '=');
    if (eq) {
        *eq = '\0';
        setenv(cmd->args[1], eq + 1, 1);
    }
    return 0;
}

int builtin_history(Command *cmd) {
    for (int i = 0; i < history.count; i++) {
        printf("%d %s\n", i + 1, history.entries[i]);
    }
    return 0;
}