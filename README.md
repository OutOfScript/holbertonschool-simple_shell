# C - Simple Shell

A simple UNIX command line interpreter written in C. It reads a command, finds the program, runs it in a child process and waits for it to finish, and its errors look like those of `/bin/sh`.

## Compilation

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```
$ ./hsh
($) /bin/ls
AUTHORS  README.md  builtins.c  execute.c  hsh  main.c  man_1_simple_shell  parse.c  path.c  shell.h
($) exit
$
```

Non-interactive mode:

```
$ echo "/bin/ls" | ./hsh
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## Features

- Displays a prompt and waits for a command
- Runs commands with arguments
- Finds commands using `PATH`, and does not call `fork` if the command does not exist
- Handles `Ctrl+D` (end of file) and `Ctrl+C`
- Returns the status of the last command

### Built-ins

| Command | Description |
| ------- | ----------- |
| `exit`  | Exits the shell |
| `env`   | Prints the current environment |

## How it works

1. `getline` reads a line from the standard input.
2. `strtok` splits it into words.
3. If the first word is a built-in, the shell runs it directly.
4. Otherwise, the shell looks for the program, using `PATH` when the name has no `/`.
5. `fork` creates a child process, and `execve` runs the program in it.
6. The parent uses `waitpid` to wait for the child, then reads the next line.

## Files

| File | Description |
| ---- | ----------- |
| `main.c` | Main loop, prompt and signals |
| `parse.c` | Splits the line into words |
| `path.c` | Finds the command in `PATH` |
| `execute.c` | Runs the command and prints errors |
| `builtins.c` | `exit` and `env` |
| `shell.h` | Header file with the prototypes |
| `man_1_simple_shell` | Manual page |
| `AUTHORS` | List of contributors |

To read the manual:

```
man ./man_1_simple_shell
```

## Limitations

Pipes, redirections, semicolons, quotes, variables and wildcards are not supported.

## Author

- Lama Althubyani
