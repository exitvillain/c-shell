# Programming for Hackers: Building a Unix Shell in C

A custom Unix shell written from scratch in pure C using POSIX system calls (`fork`, `execvp`, `wait`, `open`, `dup2`, and `pipe`)—with zero third-party libraries and a custom character-by-character input tokenizer (no `strtok`).

---
## 🎥 Video Walkthrough — Part 1 (shell_v1.c)
[![How a Linux Shell Actually Runs Commands (fork & execvp) | Building a Simple Shell in C Part 1](thumbnail3.jpeg)](https://youtube.com)

> **Watch on YouTube:** [How a Linux Shell Actually Runs Commands (`fork` & `execvp`) | Building a Simple Shell in C Part 1](https://youtube.com)

---

## 🎥 Video Walkthrough — Part 2 (shell_v2.c) — Tokenizer
[![Building a Tokenizer From Scratch (No strtok, No malloc) | Building a Simple Shell in C Part 2](https://youtube.com)](https://youtu.be/9jpGfxd0R_o)

> **Watch on YouTube:** [Building a Tokenizer From Scratch (No `strtok`, No `malloc`) | Building a Simple Shell in C Part 2](https://youtu.be/9jpGfxd0R_o)

---

## 🎥 Video Walkthrough — Part 3 (shell_v3.c) — Pipes
[![Unix Pipes: Finally Understand the File Descriptor Table | Building a Simple Shell in C Part 3](https://youtube.com)](https://youtu.be/5saRv9J7Bn4)

> **Watch on YouTube:** [Unix Pipes: Finally Understand the File Descriptor Table | Building a Simple Shell in C Part 3](https://youtu.be/5saRv9J7Bn4)

---

## 🎥 Video Walkthrough — Part 4 (shell_v4.c) — Input/Output Redirection
[![How Linux I/O Redirection Actually Works | Building a Simple Shell in C Part 4](https://youtube.com)](https://youtu.be/ss-5j0la44c)

> **Watch on YouTube:** [How Linux I/O Redirection Actually Works | Building a Simple Shell in C Part 4](https://youtu.be/ss-5j0la44c)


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

