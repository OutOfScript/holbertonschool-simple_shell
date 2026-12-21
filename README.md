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
AUTHORS    alias.c     builtins_env.c  execute.c  history.c  main.c              operators.c  path.c       run.c
README.md  builtins.c  env.c           expand.c   hsh        man_1_simple_shell  parse.c      read_line.c  search.c  shell.h  strings.c
($) exit
$
```

Non-interactive mode:

```
$ echo "/bin/ls" | ./hsh
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

With a file that contains one command per line:

```
$ ./hsh commands.txt
```

## Features

- Displays a prompt and waits for a command
- Runs commands with arguments
- Finds commands using `PATH`, and does not call `fork` if the command does not exist
- Handles `Ctrl+D` (end of file) and `Ctrl+C`
- Returns the status of the last command
- Reads the input with its own `read_line` function instead of `getline`
- Splits the line into words without `strtok`
- Runs many commands on one line with `;`, `&&` and `||`
- Replaces the variables `$NAME`, `$?` and `$$`
- Ignores comments (`#`)
- Keeps spaces inside single and double quotes
- Can run the commands of a file

### Built-ins

| Command | Description |
| ------- | ----------- |
| `alias [name[='value'] ...]` | Defines or prints aliases |
| `cd [DIRECTORY]` | Changes the directory (`$HOME` by default, `-` for the previous one) |
| `env` | Prints the current environment |
| `exit [STATUS]` | Exits the shell |
| `help [BUILTIN]` | Prints information about the built-ins |
| `history` | Prints the command lines with their numbers |
| `setenv VARIABLE VALUE` | Adds an environment variable or changes its value |
| `unsetenv VARIABLE` | Removes an environment variable |

The history is saved in `$HOME/.simple_shell_history` on exit. The number of the first line is the number of lines in this file, modulo 4096.

## How it works

1. `read_line` reads a line. It calls `read` only when its static buffer is empty.
2. The comment is removed, and the line is cut at every `;`, `&&` and `||`.
3. If the first word is an alias, its value is run instead.
4. The variables are replaced, and the command is split into words.
5. If the first word is a built-in, the shell runs it directly.
6. Otherwise, the shell looks for the program, using `PATH` when the name has no `/`.
7. `fork` creates a child process, and `execve` runs the program in it.
8. The parent uses `waitpid` to wait for the child, then goes to the next command.

## Files

| File | Description |
| ---- | ----------- |
| `main.c` | Main loop, prompt, signals and input file |
| `read_line.c` | Reads a line |
| `operators.c` | Finds operators and comments, and checks the syntax |
| `run.c` | Runs the commands of a line |
| `expand.c` | Replaces the variables and removes the quotes |
| `parse.c` | Splits a command into words |
| `path.c` | Finds the command in `PATH` |
| `execute.c` | Runs the program and prints errors |
| `env.c` | Reads and changes the environment |
| `builtins.c` | List of built-ins, `exit` and `help` |
| `builtins_env.c` | `env`, `setenv`, `unsetenv` and `cd` |
| `strings.c`, `search.c` | String functions, instead of `string.h` |
| `alias.c` | `alias` |
| `history.c` | `history` and its file |
| `shell.h` | Header file with the structures and the prototypes |
| `man_1_simple_shell` | Manual page |
| `AUTHORS` | List of contributors |

To read the manual:

```
man ./man_1_simple_shell
```

## Limitations

Pipes, redirections, wildcards and backslashes are not supported, and a command cannot continue on the next line.

## Author

- Lama Althubyani
