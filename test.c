#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(void)
{
    int fd = open("test.txt", O_CREAT | O_RDWR, 0644);
    write(fd, "hello\n", 6);

    unlink("test.txt"); 

    lseek(fd, 0, SEEK_SET); 
    char buf[20];
    int n = read(fd, buf, sizeof(buf) - 1);
    buf[n] = '\0';
    printf("%s", buf); 

    close(fd);
}