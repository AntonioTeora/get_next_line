*This project has been created as part of the 42 curriculum by <login>.*

# Description

Get Next Line implements `get_next_line(int fd)`, which reads and returns one line at
a time from a file descriptor. The implementation preserves unread data between calls
with static storage and supports configurable `BUFFER_SIZE`.

The mandatory implementation keeps one static stash. The bonus implementation keeps
one static pointer to a linked list of per-file-descriptor states.

# Instructions

Compile the mandatory sources with a configurable buffer:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

The Makefile can build the mandatory archive:

```sh
make
make bonus
make clean
make fclean
make re
```

Only `read`, `malloc`, and `free` are used as external functions.

# Resources

- POSIX `read(2)` documentation: https://man7.org/linux/man-pages/man2/read.2.html
- POSIX `open(2)` documentation: https://man7.org/linux/man-pages/man2/open.2.html
- The official 42 Get Next Line subject provided for this repository.
- C static storage duration and memory management documentation.

# Algorithm

Each call first reads only until the stash contains a newline or EOF is reached.
It then allocates exactly the returned line, extracts it from the stash, and preserves
the remaining characters for the next call. This avoids reading the entire file and
ensures that alternating file descriptors remain isolated in the bonus implementation.
