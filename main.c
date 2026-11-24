#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main()
{
    char *line;
    // int fd = open("test.txt", O_RDONLY);
    while ((line = get_next_line(0)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    // close(fd);
    return(0);
}
