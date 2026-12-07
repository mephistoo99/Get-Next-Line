*This project has been created as part of the 42 curriculum by mchaarou.*

# get_next_line

## Description

`get_next_line` is a C programming project in the 42 curriculum focused on reading a line terminated by a newline character (`\n`) or End-Of-File (`EOF`) from a file descriptor, one line at a time, across successive function calls.

The primary goals of this project are:
- Mastering **static variables** in C to preserve state (unprocessed leftover bytes) between function calls.
- Managing **dynamic heap memory** safely without memory leaks, invalid reads, or double frees.
- Understanding low-level POSIX file I/O using the `read()` system call and how the kernel tracks file offsets.
- Handling arbitrary `BUFFER_SIZE` values—from `1` byte up to `INT64_MAX - 1` (`9223372036854775806`)—without buffer overflows or undefined behavior.

---

## Instructions

### Compilation

Compile the source files alongside your `main.c` test file using `cc` with the standard 42 flags and a defined `BUFFER_SIZE`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

You can test with any positive `BUFFER_SIZE` value (e.g., `1`, `42`, `10000000`), or omit `-D BUFFER_SIZE` to use the fallback defined in `get_next_line.h`:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Usage Example

Include `get_next_line.h` in your program, open a file descriptor, and call `get_next_line(fd)` in a loop until it returns `NULL`:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

### Execution & Memory Check

Run the compiled binary and verify zero memory leaks with Valgrind:

```bash
./gnl
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```

---

## Algorithm & Technical Choices

### Static Stash & Two-Stage Pipeline

Because `read()` reads fixed chunks of `BUFFER_SIZE` bytes rather than stopping at `\n`, a single `read()` call often captures either a partial line or the end of one line alongside the beginning of the next. To solve this without losing data between calls, this implementation uses a persistent `static char *keep` stash and splits execution into two distinct stages:

1. **Chunked Reading (`ft_read_line`)**:
   - Allocates a zero-initialized read buffer of `BUFFER_SIZE + 1` bytes via `ft_malloc_zero`.
   - Loops while `!contains_newline(keep)`, reading up to `BUFFER_SIZE` bytes from `fd` and appending each chunk to `keep` via `join_strs` (which frees the previous `keep` pointer on every iteration to prevent leaks).
   - Terminates reading as soon as a `\n` is detected in `keep`, `read()` reaches `EOF` (`0`), or `read()` encounters an error (`-1`, freeing `keep` and returning `NULL`).

2. **Line Extraction & Remainder Preservation (`ft_parse_line`)**:
   - **`get_before_newline`**: Extracts and returns the substring from index `0` up to and including the first `\n` (or up to `\0` at `EOF`).
   - **`get_after_newline`**: Duplicates any leftover characters after `\n` into a newly allocated string and frees the old `keep` buffer, updating `keep` for the next call (or setting it to `NULL` if nothing remains).

### Justification

- **Single-Pass Stop Condition**: Checking `contains_newline(keep)` stops `read()` calls the moment a complete line is available in memory, avoiding unnecessary system calls and excessive memory allocation on large files.
- **Preprocessor Bounds Guard**: In `get_next_line.h`, `BUFFER_SIZE` is guarded against non-positive values (`<= 0`) and values exceeding `9223372036854775806` (`INT64_MAX - 1`), preventing signed integer overflow when allocating `BUFFER_SIZE + 1` bytes.
- **Zero-Initialized Allocations**: Using `ft_malloc_zero` guarantees null-termination across all buffer boundaries, eliminating uninitialized memory reads during string length and concatenation operations.

---

## Resources

### Classic References
- [`read(2)` — Linux Manual Page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`open(2)` — Linux Manual Page](https://man7.org/linux/man-pages/man2/open.2.html)
- *The Linux Programming Interface* by Michael Kerrisk (Chapters 4 & 5: File I/O)
- [Static Variables in C — GeeksforGeeks](https://www.geeksforgeeks.org/static-variables-in-c/)

### AI Usage
- AI was used exclusively as a conceptual learning aid to clarify low-level mechanics—specifically how the OS kernel maintains file descriptor offsets across `read()` calls, preprocessor integer limits for `BUFFER_SIZE`, and edge-case memory lifecycle tracing (`EOF` and `read() == -1`). All C code, helper utilities, and memory management logic were written and debugged manually.