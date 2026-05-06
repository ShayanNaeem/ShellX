# ShellX - A Minimal Unix Shell

A lightweight, POSIX-compliant Unix shell implementation in C. Demonstrates core systems programming concepts including process management, pipeline execution, signal handling, and job control.

## Features

- Command parsing and execution (built-in and external commands)
- Pipeline support (multiple commands chained via pipes)
- Input/Output redirection (`<`, `>`, `>>`)
- Background execution (`&`)
- Job control (fg, bg, jobs)
- Environment variable management
- Signal handling (Ctrl+C, Ctrl+Z)
- Command history with arrow keys

## Building

```bash
make
```

## Running

```bash
./shellx
```

## Built-in Commands

| Command | Description |
|---------|-------------|
| `cd [dir]` | Change current directory |
| `pwd` | Print working directory |
| `echo [args]` | Print arguments to stdout |
| `exit` | Exit the shell |
| `jobs` | List background jobs |
| `fg [job_id]` | Bring job to foreground |
| `bg [job_id]` | Resume job in background |
| `kill [pid]` | Terminate a process |
| `set [var]=[value]` | Set environment variable |
| `unset [var]` | Remove environment variable |
| `export [var]=[value]` | Export variable to children |
| `history` | Show command history |

## Example Usage

```bash
# Simple commands
ShellX $ echo "Hello, World!"
Hello, World!

# Pipelines
ShellX $ cat file.txt | grep "pattern" | wc -l

# Redirection
ShellX $ ls -la > output.txt

# Background execution
ShellX $ long_running_command &

# Job control
ShellX $ jobs
[1]  Running  long_running_command &
ShellX $ fg 1
```

## Architecture

```
ShellX/
├── src/
│   ├── main.c         # Entry point, REPL loop
│   ├── parser.c      # Command parsing
│   ├── executor.c    # Command execution
│   ├── builtin.c     # Built-in command handlers
│   ├── pipeline.c    # Pipeline execution
│   ├── job.c        # Job control
│   ├── signals.c    # Signal handling
│   ├── history.c    # Command history
│   └── utils.c      # Utility functions
├── include/
│   └── shell.h      # Header definitions
├── Makefile
└── README.md
```

## Technical Details

- **Parsing**: Recursive descent parser for command grammar
- **Execution**: Uses `fork()` + `execvp()` for external commands
- **Piping**: Creates pipe pairs with `pipe()`, connects stdout/stdin
- **Job Control**: Maintains job table with PID, status, and state
- **Signals**: Custom handlers for SIGINT, SIGTSTP, SIGCHLD

## License

MIT