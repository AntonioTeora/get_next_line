#include "../get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
	int		fd1;
	int		fd2;
	char	*line;
	char	*expected1[] = {"A1\n", "A2\n", "A3"};
	char	*expected2[] = {"B1\n", "B2"};
	int		i;

	fd1 = open("tests/fixtures/bonus_a.txt", O_RDONLY);
	fd2 = open("tests/fixtures/bonus_b.txt", O_RDONLY);
	if (fd1 < 0 || fd2 < 0)
		return (1);
	i = 0;
	while (i < 3)
	{
		line = get_next_line_bonus(fd1);
		if (!line || strcmp(line, expected1[i]) != 0)
			return (1);
		free(line);
		line = get_next_line_bonus(fd2);
		if (i < 2 && (!line || strcmp(line, expected2[i]) != 0))
			return (1);
		if (i >= 2 && line)
		{
			free(line);
			return (1);
		}
		if (line)
			free(line);
		i++;
	}
	line = get_next_line_bonus(fd1);
	if (line)
	{
		free(line);
		return (1);
	}
	line = get_next_line_bonus(fd2);
	if (line)
	{
		free(line);
		return (1);
	}
	close(fd1);
	close(fd2);
	printf("BONUS PASS\n");
	return (0);
}
