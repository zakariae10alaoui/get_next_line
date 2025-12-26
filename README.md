Get Next Line
    This project has been created as part of the 42 curriculum by zel-alao.

Description
    Get Next Line is a C function that reads and returns a single line from a file descriptor. The project teaches fundamental concepts in systems programming, including:

    Static variable usage and memory persistence
    File descriptor management and system calls
    Dynamic memory allocation and buffer management
    Efficient I/O operations

    The main challenge is to handle files of any size, with lines of varying lengths, while reading data in fixed-size chunks (BUFFER_SIZE) and maintaining state between function calls.
Project Goal
    Implement a function get_next_line() that:

    Returns one line at a time from a file descriptor
    Works with any buffer size (compile-time parameter)
    Handles multiple file descriptors simultaneously (bonus)
    anages memory efficiently without leaks
    Works with both files and standard input

Instructions
    Compilation
    The project uses a compile-time flag -D BUFFER_SIZE=n to define the buffer size for reading:
    # Compile with BUFFER_SIZE of 42
    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o test

    # Compile with default BUFFER_SIZE (if not specified, uses default in .h file)
    cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c -o test
Usage Example
    #include "get_next_line.h"
    #include <fcntl.h>
    #include <stdio.h>

    int main(void)
    {
        int fd;
        char *line;
        
        // Open a file
        fd = open("test.txt", O_RDONLY);
        if (fd == -1)
            return (1);
        
        // Read line by line
        while ((line = get_next_line(fd)) != NULL)
        {
            printf("%s", line);
            free(line);  // Caller must free the returned line!
        }
        
        close(fd);
        return (0);
    }
Testing
    # Create a test file
    echo -e "First line\nSecond line\nThird line" > test.txt

    # Test with different BUFFER_SIZE values
    cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c main.c
    ./a.out

    cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
    ./a.out

    cc -Wall -Wextra -Werror -D BUFFER_SIZE=9999 get_next_line.c get_next_line_utils.c main.c
    ./a.out
Memory Leak Testing
    # Check for memory leaks with valgrind
    valgrind --leak-check=full --show-leak-kinds=all ./a.out

Resources
--[for static variable](https://youtu.be/m1E9VdX2pic?si=zGgYSlF2YnvxnOM5)
        --(https://youtu.be/MVeN3GDwjUg?si=q8Jodfdegk92EfRq)
--[for system call](https://youtu.be/lhToWeuWWfw?si=EZqlhX9LULj48niB)
--[for file descriptors](https://youtu.be/saMebwRO-Q8?si=Imc5isaAO7xqvE_F)
        --(https://youtu.be/WCrTRPu1bQk?si=OFOEH_appirZ0Msp)
    AI Usage Statement
        How AI Was Used in This Project
        AI tools (Claude/gemini) were used as learning assistants in the following ways:
        ✅ Permitted Uses (Educational Support):

        Concept Explanation

        Understanding file descriptors and how the operating system manages them
        Learning about static variables
        Clarifying the behavior of system calls like read() open()


        Theory Deep Dives

        Asking "why" questions
        Understanding edge cases: "What happens when BUFFER_SIZE is 1?"
        Learning about memory management and leak prevention


        Debugging Guidance

        Understanding error messages and segmentation faults
        Learning to use Valgrind and interpret results

        Code Review and Best Practices

        After implementing, asking for feedback on approach
        Learning about proper error handling patterns
        Understanding norm compliance

    ❌ NOT Used For:

    Writing the actual implementation
    Generating complete functions
    Directly solving coding problems
    Copy-pasting code solutions

Algorithm Steps
1. INITIALIZATION
   - Static variable 'holder' stores unprocessed data from previous call

2. READING LOOP
   Repeat until '\n' is found or EOF:
   a. Allocate buffer of size BUFFER_SIZE
   b. Read from file descriptor into buffer
   c. Join buffer with holder data
   d. Check if '\n' exists in accumulated data

3. LINE EXTRACTION
   If '\n' found:
   - Extract everything up to and including '\n'
   - Save remainder back to static 'holder'
   - Return the line
   
   If EOF reached (no more data):
   - Return any remaining data (without '\n')
   - Clear holder
   - Next call returns NULL

4. ERROR HANDLING
   - Return NULL on read error
   - Return NULL when nothing left to read

   Helper Functions Implemented
    Located in get_next_line_utils.c:

    ft_strlen: Calculate string length (for memory allocation)
    ft_strchr: Find first occurrence of character (locate \n)
    ft_strjoin: Concatenate two strings (combine buffers)
    ft_strdup: Duplicate a string (for line extraction)
    ft_substr: Extract substring (for splitting at \n)
