# pipex

> A program that reproduces shell piping between two commands — `< infile cmd1 | cmd2 > outfile` — using processes, pipes, and redirections. A 1337 (42 Network) project on Unix system programming.

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white)
![Unix](https://img.shields.io/badge/Unix-system%20calls-333333?style=flat-square&logo=linux&logoColor=white)
![1337](https://img.shields.io/badge/1337-42%20Network-000000?style=flat-square)

## Overview

`pipex` recreates what the shell does when you run `< infile cmd1 | cmd2 > outfile`. It:

```
./pipex infile "cmd1" "cmd2" outfile
```
reads from `infile`, runs `cmd1`, pipes its output into `cmd2`, and writes the result into `outfile`. Under the hood it uses the core Unix process and I/O system calls to wire everything together.

## How it works

- **`fork()`** — creates a child process for each command.
- **`pipe()`** — creates the channel that connects `cmd1`'s output to `cmd2`'s input.
- **`dup2()`** — redirects `stdin`/`stdout` to the files and the pipe ends.
- **`execve()`** — replaces the process image to run each command, after resolving it in the `PATH`.
- Parsing of arguments and the `PATH` environment, plus error handling for missing files/commands.

## Build & use

```bash
git clone https://github.com/mouhcine-anter/pipex.git
cd pipex
make

# equivalent to:  < infile grep hello | wc -l > outfile
./pipex infile "grep hello" "wc -l" outfile
```

## What I learned

- Unix **process creation and management** (`fork`, `wait`).
- **Inter-process communication** with pipes and file-descriptor redirection (`dup2`).
- Running external programs with **`execve`** and resolving them through `PATH`.
- Robust argument parsing and error handling for a shell-like tool.

## Tech

`C` · `fork` · `pipe` · `dup2` · `execve` · `Make`

---

**Author:** Mouhcine Anter
[LinkedIn](https://www.linkedin.com/in/mouhcine-anter-bb9b712b6/) · [GitHub](https://github.com/mouhcine-anter)

<sub>Built as part of the 1337 (42 Network) curriculum.</sub>
