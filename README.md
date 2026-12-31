*This project has been created as part of the 42 curriculum by rawabdal*

# Get_Next_Line

## Description

`get_next_line` is a C function that returns the next line of a file each time it is called:

```c
char *get_next_line(int fd);
```

Calling it in a loop reads a whole file, one line at a time, without knowing the file's size or the length of its lines in advance.

| Situation | Return value |
|---|---|
| A line was read | The line, including its `\n` |
| Last line, with no `\n` at the end of the file | The line, without a `\n` |
| Nothing left to read, or an invalid `fd` | `NULL` |

Each returned line is allocated with `malloc`, so the caller must `free` it.

The main challenge is that `read` knows nothing about lines. It returns a fixed number of bytes, which may stop in the middle of a line or contain several lines. The function therefore has to remember what it has read but not yet returned, which is done with a **static variable**.

### Files

| File | Contents |
|---|---|
| `get_next_line.c` | `get_next_line` and the two functions that split the text |
| `get_next_line_utils.c` | String helpers: search, length, copy, join and substring |
| `get_next_line.h` | Prototypes, includes and the default `BUFFER_SIZE` |
| `main.c` | Small test program that prints `file.txt` line by line |

## Instructions

### Compile and run

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
./a.out
```

The test program reads any file given to the file descriptor. `BUFFER_SIZE` is the number of bytes requested by each `read`. Without the `-D` option, it defaults to 42.

### Use it in a project

Include `get_next_line.h`, and compile `get_next_line.c` and `get_next_line_utils.c` with your own files:

You may add main.c
```c
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

### Check for memory errors

```bash
cc -g -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
valgrind --leak-check=full ./a.out
```

Different buffer sizes test different cases: `1` needs many reads per line, while `10000` can read several lines at once.

## Algorithm

### Overview

The function uses three strings:

| Variable | Role | Lifetime |
|---|---|---|
| `buffer` | Receives the bytes from each `read` | One call |
| `line` | Collects text until it contains a full line | Returned to the caller |
| `remainder` | Holds the text found after the `\n` | Static: kept between calls |

Each call follows these steps:

1. **Start from the leftovers.** `line` takes over the `remainder` of the previous call, and `remainder` is reset to `NULL`.
2. **Read until there is a full line.** While `line` has no `\n`, read up to `BUFFER_SIZE` bytes into `buffer`, end it with `\0`, and join it onto `line`. Stop at the end of the file.
3. **Split.** If there is text after the `\n`, copy it into `remainder` and shorten `line` so that it ends at the `\n`.
4. **Return `line`.** It is `NULL` if there was nothing left.

### Example

With `BUFFER_SIZE` = 3 and a file containing `eat\nslimy\npizzas`:

| Call | `line` starts as | Reads | `line` before the split | Returned | New `remainder` |
|---|---|---|---|---|---|
| 1 | `NULL` | `eat`, `\nsl` | `eat\nsl` | `eat\n` | `sl` |
| 2 | `sl` | `imy`, `\npi` | `slimy\npi` | `slimy\n` | `pi` |
| 3 | `pi` | `zza`, `s` | `pizzas` | `pizzas` | `NULL` |
| 4 | `NULL` | nothing | `NULL` | `NULL` | `NULL` |

### Why this approach

**A static variable for the leftovers.** Bytes consumed by `read` are not returned by the next `read`, so any text after the `\n` would be lost if it were not saved. A static variable keeps its value between calls without a global variable or an extra parameter.

**Join first, split once.** All the text is collected in `line`, and the split only happens after the loop. An earlier version split `buffer` inside the loop, so the same block was the target of `read`, the source of both pieces and one of the pieces. This led to double frees. Now `buffer` is only ever used for reading.

**Checking `line` for the `\n`, not `buffer`.** The leftovers may already contain one or more full lines. Checking `line` finds them immediately, so the function only reads when it needs more text. This matters for input such as a terminal, where an unnecessary `read` would block.

**Memory that grows with the line.** The length of a line is unknown, so a fixed-size array could be too small. `ft_strjoin` allocates a block of the right size for each join.

### Memory ownership

Each block has one owner at a time, which prevents both leaks and double frees:

| Function | Frees |
|---|---|
| `ft_substr` | Nothing: it only copies |
| `ft_strjoin` | `s1`, which is replaced by the result, but never `s2` |
| `get_line` | The old, longer `line`, once it has been shortened |
| `get_next_line` | `buffer`, once per call |
| The caller | Each returned line |

`get_remainder` takes a `char **` because it has to change which block `line` points to in `get_next_line`, not just read it.

## Resources

[Medium - Guide on reading a full file](https://medium.com/@lannur-s/gnl-c3cff1ee552b)

[Medium - Fishing for Lines - Memory Allocation](https://medium.com/@lannur-s/42-get-next-line-guide-string-approach-chapter-3-understanding-the-subject-5101454806ce)

[The Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html)

### AI Usage

AI was not used for creation, writing, or editing any code during this project. AI was only used to help write out the README, and for learning purposes when any idea was unclear and needed explanation, and for debugging in unfound leak cases, after valgrind and all other options were exhausted.