#include "../get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int check_file(char *path, char **expected, int count)
{
	int		fd;
	char	*line;
	int		i;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (1);
	i = 0;
	while (i < count)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (strcmp(line, expected[i]) != 0)
		{
			printf("FAIL %s line %d\n", path, i + 1);
			free(line);
			close(fd);
			return (1);
		}
		free(line);
		i++;
	}
	while (i < count)
	{
		printf("FAIL %s missing line %d\n", path, i + 1);
		return (1);
	}
	line = get_next_line(fd);
	if (line)
	{
		printf("FAIL %s extra line\n", path);
		free(line);
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

static int test_stdin(void)
{
	char	*line;
	char	*expected[] = {"Hello\n", "world"};
	int		i;

	i = 0;
	while (i < 2)
	{
		line = get_next_line(0);
		if (!line || strcmp(line, expected[i]) != 0)
		{
			if (line)
				free(line);
			return (1);
		}
		free(line);
		i++;
	}
	return (0);
}

int main(int argc, char **argv)
{
	char	*empty[] = {NULL};
	char	*one[] = {"single line\n"};
	char	*no_end[] = {"first\n", "second", ""};
	char	*many[] = {"\n", "alpha\n", "beta\n", "gamma"};
	char	*long_line[] = {
		"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789\n"
	};
	int		fd;
	int		status;

	status = 0;
	if (argc == 2 && strcmp(argv[1], "-") == 0)
		return (test_stdin());
	status |= check_file("tests/fixtures/empty.txt", empty, 0);
	status |= check_file("tests/fixtures/one.txt", one, 1);
	status |= check_file("tests/fixtures/no_end.txt", no_end, 2);
	status |= check_file("tests/fixtures/mixed.txt", many, 4);
	status |= check_file("tests/fixtures/long.txt", long_line, 1);
	status |= get_next_line(-1) != NULL;
	status |= get_next_line(99999) != NULL;
	fd = open("tests/fixtures/one.txt", O_RDONLY);
	if (fd >= 0)
	{
		close(fd);
		status |= get_next_line(fd) != NULL;
	}
	fd = open(".", O_RDONLY);
	if (fd >= 0)
	{
		status |= get_next_line(fd) != NULL;
		close(fd);
	}
	if (status == 0)
		printf("MANDATORY PASS\n");
	else
		printf("MANDATORY FAIL\n");
	return (status);
}
