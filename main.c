/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dporhomo <dporhomo@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 22:27:33 by dporhomo          #+#    #+#             */
/*   Updated: 2025/12/21 02:17:36 by dporhomo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "GNL/get_next_line.h"
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <limits.h>

int	main(void)
{
	printf("\n---------- Test GNL Mandatory -------\n\n");
	int		fd;
	char	*line;
	int		i;

	printf("------ Open one file with 3 lines -------\n");
	fd = open("text.txt", O_RDONLY);
	if (fd == -1)
	{
		printf("Error opening txt file ⛔\n");
		return (1);
	}
	i = 1;
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
		{
			printf("NULL: end of file reached.");
			break ;
		}
		printf("Line %d: %s", i, line);
		free(line);
		i++;
	}
	close(fd);

	printf("\n\n---------- Unexistent file or incorrected fd ----------------\n");
	int		fd42;

	fd42 = 42;
	line = get_next_line(fd42);
	if (line == NULL)
		printf("\nfd42 was equal to 42. Function gnl correctly returned NULL;\n");
	free(line);
	close(fd42);

	printf("\n------- Reading from 'touch' file without 'n' --------------- \n");
	int		fd5;
	char	*line5;
	int		j;

	fd5 = open("file5", O_RDONLY);
	j = 1;
	while (1)
	{
		line5 = get_next_line(fd5);
		if (line5 != NULL)
		{
			printf("Line %d: %s", j, line5);
			free(line5);
		}
		else if (line5 == NULL)
		{
			printf("NULL: end of file reached.");
			break ;
		}
		else
			printf("[⛔FD %d]: (EOF or Error)\n", fd5);
		j++;
	}
	close(fd5);

	printf("\n\n-------- Long file with 1 line no end line -------------------\n");
	int		fd4;
	char	*long_line;

	fd4 = open("long_line.txt", O_RDONLY);
	long_line = get_next_line(fd4);
		if (long_line)
		{
			printf("[✅FD %d]: %s", fd4, long_line);
			free(long_line);
		}
		else
			printf("[⛔FD %d]: (EOF or Error)\n", fd4);
	close(fd4);

	printf("\n---- Test GNL Mandatory completed ----\n");

	return (0);
}
