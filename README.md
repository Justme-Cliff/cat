# cat-clone

A small C program that reads one or more files and prints their contents to
standard output, concatenated together — basically a minimal version of the
Unix `cat` command.

## Building

```sh
gcc main.c -o main
```

## Usage

```sh
./main <files> [--help]
```

Examples:

```sh
./main file.txt              # print one file
./main a.txt b.txt c.txt     # print several files, back to back
./main --help                # show usage and exit
```

## How it works

The program is split into three parts:

1. **`parse_arguments`** — walks through the command-line arguments and
   collects the file paths into an `arguments` struct. The program name
   (`argv[0]`) is skipped, and `--help` prints usage then exits immediately.

2. **`read_file`** — opens a file and reads it in 128-byte chunks
   (`MAX_LEN`). The destination buffer starts small and doubles in size
   (via `realloc`) whenever it's about to fill up, so files of any size are
   handled without knowing the length ahead of time. The buffer is
   null-terminated and handed back to the caller, who is responsible for
   freeing it.

3. **`main`** — loops over every file, reads it, and appends the contents
   onto one growing buffer. The combined result is written out with `fwrite`
   (rather than `printf`) so that raw bytes pass through unchanged. All
   allocated memory is freed before exiting.

## Notes

- Memory is dynamically allocated and freed; there are no fixed file-size
  limits.
- If a file can't be opened (or an allocation fails), the program prints an
  error with `perror` and exits.
# cat
