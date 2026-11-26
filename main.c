#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main()
{
    char *line;
    int fd = open("testnull.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return(0);
}
