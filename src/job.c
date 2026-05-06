#include "shell.h"

void add_job(pid_t pid, char *cmd, JobState state, int is_background) {
    int job_id = 1;
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid == 0) {
            job_id = i + 1;
            break;
        }
    }

    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid == 0) {
            jobs[i].job_id = job_id;
            jobs[i].pid = pid;
            strncpy(jobs[i].command, cmd, MAX_LINE - 1);
            jobs[i].command[MAX_LINE - 1] = '\0';
            jobs[i].state = state;
            jobs[i].is_background = is_background;
            job_count++;
            return;
        }
    }
}

void remove_job(pid_t pid) {
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid == pid) {
            jobs[i].pid = 0;
            jobs[i].command[0] = '\0';
            jobs[i].state = DONE;
            job_count--;
            return;
        }
    }
}

void update_job_status(pid_t pid, int status) {
    for (int i = 0; i < MAX_JOBS; i++) {
        if (jobs[i].pid == pid) {
            if (WIFEXITED(status)) {
                jobs[i].state = DONE;
            } else if (WIFSIGNALED(status)) {
                jobs[i].state = TERMINATED;
            } else if (WIFSTOPPED(status)) {
                jobs[i].state = STOPPED;
            }
            return;
        }
    }
}

void list_jobs(void) {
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
            printf("[%d] %s\t%s\n", jobs[i].job_id, state_str, jobs[i].command);
        }
    }
}