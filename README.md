# Programming for Hackers: Building a Unix Shell in C

A custom Unix shell written from scratch in pure C using POSIX system calls (`fork`, `execvp`, `wait`, `open`, `dup2`, and `pipe`)—with zero third-party libraries and a custom character-by-character input tokenizer (no `strtok`).

---

## 🎥 Video Walkthrough — Part 1

[![Programming for Hackers #1: How a Linux Shell Actually Runs Commands (fork & execvp in C)](thumbnail3.jpeg)](https://www.youtube.com/watch?v=04XoZA1hxS0)

> **Watch on YouTube:** [Programming for Hackers #1: How a Linux Shell Actually Runs Commands (`fork` & `execvp` in C)](https://www.youtube.com/watch?v=04XoZA1hxS0)

---

## 📚 Series Roadmap & Source Files

| Episode | Topic | Core System Calls / Concepts | Status |
| :--- | :--- | :--- | :--- |
| **Part 1** | Command Execution | `fork()`, `execvp()`, `wait(NULL)`, `char *argv[]` | ✅ [Watch Video](https://www.youtube.com/watch?v=04XoZA1hxS0) |
| **Part 2** | Custom String Tokenizer | `fgets()`, in-place `\0` null-termination, pointer arrays | 🔜 Coming Soon |
| **Part 3** | File I/O Redirection (`<`, `>`) | `open()`, `dup2()`, standard file descriptors (`0`, `1`) | 🔜 Coming Soon |
| **Part 4** | Unix Pipes (`\|`) | `pipe()`, multi-child `fork()`, closing unused FDs | 🔜 Coming Soon |

---

## ⚡ Quick Start

Compile with `clang` or `gcc` and run:

```bash
clang shell_v1.c -o shell
./shell
```

## Example (what shell_v3.c can do)
```bash
$ ls -la
$ grep main < shell_v3.c
$ ls -l /tmp
$ cat shell.c
$ ls | grep hello.c
$ ls > somefile.txt
$ sort < somefile.txt
$ ls      >   somefile.txt
$      ls   >  somefile.txt
$ ls -la | grep .c
$ whoami
$ ls       -la
$     ls
$   ls   -l  /tmp
$      ls | grep hello
``` 

---

## Version 1 

In version 1, i built a tokenizer manualy without using strtok or the string type. Basic command execution works using fork() and execvp(), 

## Version 2

Implemented piping. 

## Version 3 

Implemented input < and output > file redirection

## Summary

This project is a minimal Unix-like shell written in C that demonstrates how command execution works at a low level.

It takes raw user input, tokenizes it into arguments, and executes commands using `fork` and `execvp`.

The goal of this project is to understand the exact mechanics behind how shells, reverse shells, and command execution work under the hood — without relying on external libraries or abstractions.

---

## Features

- Interactive command prompt (`$`)
- Custom tokenizer (no `strtok` or libraries)
- In-place string parsing using `'\0'` termination
- Argument vector construction (`argv`-style)
- Process creation using `fork()`
- Command execution using `execvp()`
- Parent process synchronization using `wait()`
- Basic error handling using `perror()`

---

## Why This Matters (Security & Systems)

Understanding how input becomes commands and how commands become processes is critical for:

- Command injection vulnerabilities
- Remote code execution (RCE)
- Reverse shells and web shells
- Post-exploitation workflows

This project strips away abstraction and shows exactly what happens when a system executes a command.

