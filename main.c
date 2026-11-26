#include <fcntl.h>
#include <stdio.h>
#include "get_next_line_bonus.h"

int main()
{
    int fd1;
    int fd2;
    char *line1;
    char *line2;
    fd1 = open("test.txt", O_RDONLY);
    fd2 = open("test2.txt", O_RDONLY);
    if (fd1 < 1 ||fd2 < 1)
        return (1);
    line1 = get_next_line(fd1);
    line2 = get_next_line(fd2);
    while (line1 || line2)
    {
        if (line1)
            printf("fd1  = %s\n", line1);
        if (line2)
            printf("fd2  = %s\n", line2);
        free(line1);
        free(line2);
        line1 = get_next_line(fd1);
        line2 = get_next_line(fd2);
    }
    close(fd1);
    close(fd2);
    return(0);
}
