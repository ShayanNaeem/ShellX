#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_ARGS 64
#define MAX_JOBS 16
#define MAX_HISTORY 100

typedef enum {
    NONE,
    IN_REDIRECT,    /* < */
    OUT_REDIRECT,   /* > */
    APPEND_REDIRECT, /* >> */
    PIPE            /* | */
} RedirectType;

typedef struct {
    char *args[MAX_ARGS];
    int arg_count;
    RedirectType redirect_in;
    char *redirect_file_in;
    RedirectType redirect_out;
    char *redirect_file_out;
    int is_background;
} Command;

typedef enum {
    RUNNING,
    STOPPED,
    DONE,
    TERMINATED
} JobState;

typedef struct {
    int job_id;
    pid_t pid;
    char command[MAX_LINE];
    JobState state;
    int is_background;
} Job;

typedef struct {
    char *entries[MAX_HISTORY];
    int count;
    int current;
} History;

extern Job jobs[MAX_JOBS];
extern int job_count;
extern History history;
extern volatile sig_atomic_t sigint_received;

void init_shell(void);
void run_loop(void);
char *read_line(void);
Command *parse_command(char *line);
void execute_command(Command *cmd);
int execute_pipeline(Command **cmds, int count);
int is_builtin(Command *cmd);
int builtin_cd(Command *cmd);
int builtin_pwd(Command *cmd);
int builtin_echo(Command *cmd);
int builtin_exit(Command *cmd);
int builtin_jobs(Command *cmd);
int builtin_fg(Command *cmd);
int builtin_bg(Command *cmd);
int builtin_kill(Command *cmd);
int builtin_set(Command *cmd);
int builtin_unset(Command *cmd);
int builtin_export(Command *cmd);
int builtin_history(Command *cmd);
void add_job(pid_t pid, char *cmd, JobState state, int is_background);
void remove_job(pid_t pid);
void update_job_status(pid_t pid, int status);
void list_jobs(void);
void handle_signal(int sig);
void add_to_history(char *cmd);
void show_history(void);
void free_command(Command *cmd);
void free_commands(Command **cmds, int count);

#endif