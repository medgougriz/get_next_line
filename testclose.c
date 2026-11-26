#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main(void)
{
    int     fd;
    char    *buf = malloc(50 * 1024 * 1024); // 50 MB

    fd = open("test.bin", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, buf, 50 * 1024 * 1024); // كتابة في RAM فقط
    
    sleep(5); // ننتظر 5 ثوانٍ والملف ما زال مفتوحاً (قبل close)

    fsync(fd); // إجبار النقل للقرص الصلب
    close(fd);
    free(buf);
    return (0);
}
