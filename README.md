*This project has been created as part of the 42 curriculum by mgougriz.*

## Description

**get_next_line** is a C function that reads from a file descriptor and returns **one line per call**, including the trailing `\n` when present. Calling it in a loop reads an entire file (or stdin) line by line, whatever the value of `BUFFER_SIZE`.

```c
char *get_next_line(int fd);
```

- Returns the line that was read, or `NULL` if there is nothing left to read or an error occurred.
- The caller must `free` every returned line.
- Allowed external functions: `read`, `malloc`, `free`.

The goal of the project is to learn about **static variables**, **file descriptors**, **dynamic memory management**, and how to handle partial reads of unknown size.

### Project files

**Mandatory**

| File | Content |
|---|---|
| `get_next_line.h` | Includes (`stdlib.h`, `unistd.h`), `BUFFER_SIZE` default value, prototypes |
| `get_next_line.c` | `get_next_line`, `ft_reading`, `ft_strnewline`, `ft_rest`, `ft_free` |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strjoin`, `ft_find` (plus static helpers `ft_strdup`, `ft_add`) |

**Bonus**

| File | Content |
|---|---|
| `get_next_line_bonus.h` | Includes (`stdlib.h`, `unistd.h`), `BUFFER_SIZE` and `FD_MAX` macros, prototypes |
| `get_next_line_bonus.c` | `get_next_line` (supports **multiple file descriptors** via `static char *pending[FD_MAX]`), `ft_reading`, `ft_strnewline`, `ft_rest`, `ft_free` |
| `get_next_line_utils_bonus.c` | `ft_strlen`, `ft_strjoin`, `ft_find` (plus static helpers `ft_strdup`, `ft_add`) |

## Instructions

### Compilation

Mandatory part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

Bonus part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

`BUFFER_SIZE` can be any positive value (1, 42, 100, ...). If it is not defined at compile time, the header sets a default value.

### Execution

```bash
./gnl
```

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
	int   fd = open("file.txt", O_RDONLY);
	char *line;

	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

## Algorithm

### Overview

The algorithm keeps the text that was read but not yet returned in a **static variable** (`pending`). Each call does three steps:

1. **Read**: `ft_reading` calls `read()` with a buffer of `BUFFER_SIZE` bytes and appends the result to `pending` (with `ft_strjoin`), and repeats until `pending` contains a `\n` or `read()` returns `0` (EOF).
2. **Extract**: `ft_strnewline` allocates a new string and copies `pending` up to and including the first `\n`.
3. **Trim**: `ft_rest` allocates a new string with what follows the `\n`, frees the old `pending`, and stores the new one for the next call. If nothing is left, it returns `NULL`.

### Why a static variable?

`read()` consumes bytes and cannot give them back. A single read can return `"hello\nwor"`: the line `"hello\n"` is returned, but `"wor"` belongs to the next line and must not be lost. A `static` variable keeps its value **between calls**, so `pending` carries the leftover text over to the next call. A local variable would be destroyed when the function returns.

### Why this approach?

- **Reads only what is needed**: the loop stops as soon as a `\n` is found, so the file is never fully loaded in memory.
- **Works with any `BUFFER_SIZE`**: with `BUFFER_SIZE=1` it simply loops more times; with a huge value it still works because leftover text is kept.
- **Simple and safe memory handling**: a single static pointer, a single buffer that is freed after each read loop, and every error path frees everything and returns `NULL`.
- **Trade-off**: `ft_strjoin` reallocates `pending` at each read, so very long lines with a tiny `BUFFER_SIZE` cost more copies. This was accepted in exchange for simplicity and readability, since the subject restricts the allowed functions and the number of helpers per file.

### Bonus: multiple file descriptors

In the mandatory part there is one `static char *pending`, so alternating between two fds would mix their data. The bonus uses **one static pointer per fd**:

```c
static char *pending[FD_SETSIZE];
```

Each fd has its own leftover text, so you can read `fd1`, then `fd2`, then `fd1` again without losing your position in either file. The logic is otherwise identical to the mandatory part, only indexed with `pending[fd]`.

**Note:** The maximum supported `FD_MAX` is **1048576**; if it is set higher (or to 0 or less), `get_next_line` returns `NULL`.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`

### Books
- W. Richard Stevens and Stephen A. Rago, *Advanced Programming in the UNIX Environment*, 3rd Edition, Addison-Wesley, 2013. The File I/O chapter covers `read`, file descriptors and buffering.
- Michael Kerrisk, *The Linux Programming Interface: A Linux and UNIX System Programming Handbook*, No Starch Press, 2010. The File I/O chapters cover the universal I/O model and `read` behavior.

### Articles and documentation
- [Input/Output system calls in C: create, open, close, read, write (GeeksforGeeks)](https://www.geeksforgeeks.org/c/input-output-system-calls-c-create-open-close-read-write/)
- [Handling a file by its descriptor in C (codequoi)](https://www.codequoi.com/en/handling-a-file-by-its-descriptor-in-c/)
- [System V Application Binary Interface, Generic ABI 4.1 (SCO)](https://www.sco.com/developers/devspecs/gabi41.pdf)
- `man 2 read`, `man 3 malloc`, `man 3 free`

### Videos
- [Understanding File Descriptors in Unix/Linux — You Suck at Programming](https://www.youtube.com/watch?v=o9iZucYSkQA)
- [What's behind a file descriptor in Linux? Also, i/o redirection with dup2 — Chris Kanich](https://www.youtube.com/watch?v=rW_NV6rf0rM)
- [File Descriptors: How Linux Tracks Open Files — Beast Yt Tutorials](https://www.youtube.com/watch?v=uA06HG7FbEc)

### Use of AI

AI was used as a learning and checking aid; it did not write the project for me.

* **Debugging**: finding and understanding bugs and edge cases in my code (for example `ft_free` freeing the `char **` itself instead of the string it points to, and a wrong `if (!pending)` condition that caused a leak and a possible segfault), and checking behavior with different `BUFFER_SIZE` values (1, 42, 10000000), empty files, files without a final `\n`, and invalid file descriptors.
* **Concepts**: understanding how `read` behaves (returns `0` at EOF, `-1` on error, and can read past the end of the current line), how static variables keep their value between calls, why leftover text must be stored between calls, and how to handle several file descriptors at once in the bonus with one static pointer per fd.
* **Naming and structure**: getting suggestions for clearer variable and function names (`rest` → `pending`, `ft_rest` → `ft_read_pending`, etc.), and help structuring and writing this README.
* **Implementation**: I wrote all the functions myself, and I can explain every line of them.