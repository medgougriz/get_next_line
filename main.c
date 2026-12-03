#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	line = get_next_line(fd);
	printf("%s", line);
	free(line);
	if (read(fd, 0, 0) < 0)
	{
    	free(pending);
    	pending = NULL;
    	return (NULL);
	}
	close(fd);
	line = get_next_line(fd);
	printf("%s", line);
	free(line);
	return (0);
}