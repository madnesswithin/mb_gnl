# mb_gnl
Get Next Line is a C project that implements a buffered line-reading function for file descriptors. It returns one line per call, handles EOF and partial reads, supports variable BUFFER_SIZE values, and teaches static variables, memory management, and robust low-level I/O handling.
## Description

The **get_next_line** project consists of implementing a function that reads and returns a line from a file descriptor, one call at a time.

The goal of this project is to deepen the understanding of:
- File descriptors
- Static variables
- Memory management
- Reading data incrementally using the `read()` system call

The function must return each line **including the newline character (`\n`)**, except when the end of the file is reached without a trailing newline.

This project must work with different values of `BUFFER_SIZE` and handle various edge cases such as empty files, very small or very large buffers, and invalid file descriptors.

---

## Instructions

### Compilation

Compile the project using `cc` with the required flags:
no
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
main.c get_next_line.c get_next_line_utils.c

```

You can change the value of BUFFER_SIZE to test different behaviors:
```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=8
-D BUFFER_SIZE=9999
```

## Execution
Run the compiled program:
```bash
./a.out <file.txt>
```

## Algorithm Overview

The algorithm works in **four main steps**:

1. **Read from the file descriptor** 
   - Data is read into a buffer of size `BUFFER_SIZE`. 
   - Reading continues until a newline (`\n`) is found or EOF is reached. 

2. **Store data in a persistent buffer** 
   - Read data is appended to a temporary storage called **stack**. 

3. **Extract the next line** 
   - Characters are extracted from the start of `stack` up to and including `\n`. 

4. **Update the stack** 
   - The extracted line is removed from `stack`. 
   - Any remaining data is kept for the next call to `get_next_line`. 

> This ensures that **each call to `get_next_line` returns exactly one line**.

---

## Static Variables

This project relies on a **static variable** to function correctly. 

In C, a static variable declared inside a function: 
- Is initialized only once 
- Preserves its value between multiple calls 
- Exists for the entire lifetime of the program 

In `get_next_line`, a static variable `stack` is used to store unread data between calls. This is essential because: 
- A line may not be fully read in a single `read()` call 
- Remaining characters after a newline must not be lost 
- Each call must continue reading **exactly where the previous call stopped** 

Without a static variable, it would be impossible to implement `get_next_line` while respecting the requirement of returning **one line per call**.

---

## Error Management

The function handles errors by: 
- Returning `NULL` if `read()` fails 
- Returning `NULL` for invalid file descriptors 
- Safely freeing allocated memory to prevent leaks 

Passing an unreadable file descriptor (e.g., `42`) correctly results in an error return.

---

## AI Usage

AI tools were used as a learning and assistance resource, specifically for:
- Understanding the behavior and usage of static variables
- Clarifying algorithm structure for get_next_line
- Reviewing explanations, documentation wording, and README formatting

All code logic, implementation decisions, and final validation were done manually by the student. AI was only used for guidance and educational purposes.

## Sources

**References / Documentation:** 
- [man read](https://man7.org/linux/man-pages/man2/read.2.html) 
- [man malloc](https://man7.org/linux/man-pages/man3/malloc.3.html) 
- 42 School documentation and subject PDF 
- [GeeksforGeeks: Reading Files Line by Line in C](https://www.geeksforgeeks.org/c-program-read-file-line-line/)
- [man open](https://man7.org/linux/man-pages/man2/open.2.html) 
