#include "shell.h"

void handle_signal(int sig) {
    if (sig == SIGINT) {
        sigint_received = 1;
    } else if (sig == SIGCHLD) {
        int status;
        pid_t pid;
        while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
            update_job_status(pid, status);
            remove_job(pid);
        }
    }
}