# BadShell (BS)

A simple (and terrible!) shell written in C. As the repo description says, it's full of bugs, so it's not intended for real-world use.

---

## Editing & Extending

This repository includes a `.devcontainer` configuration so you can load straight into a container if you so wish.

1. Clone this repository and open the folder in an environment that supports dev containers.
2. Good luck.

## Building & Running

Compile all C source files into a single executable:

```bash
gcc **/*.c -o badshell
```

> **Note:** If your shell does not automatically expand `**/*.c`, compile using `gcc src/*.c -o badshell`.

Run the shell:

```bash
./badshell
```
