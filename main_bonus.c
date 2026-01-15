/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   main_bonus.c									   :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: dporhomo <dporhomo@student.42prague.com	+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2025/12/11 22:27:33 by dporhomo		  #+#	#+#			 */
/*   Updated: 2025/12/22 18:50:07 by dporhomo		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "GNL/get_next_line_bonus.h"
#include <stdio.h>
#include <string.h>
#include <fcntl.h>

int	main(void)
{
	printf("\n---------- Test GNL Bonus -------\n\n");
	//int		fd0;
	int		fd1;
	int		fd2;
	int		fd3;


	//char	*line0;
	char	*line1;
	char	*line2;
	char	*line3;
	int		lines_to_read = 3;
	// Read 4 lines to hit EOF on our 3-line files

	// 1. Open all files simultaneously
	//fd0 = 0;
	fd1 = open("file1.txt", O_RDONLY);
	fd2 = open("file2.txt", O_RDONLY);
	fd3 = open("file3.txt", O_RDONLY);

	if (fd1 == -1 || fd2 == -1 || fd3 == -1)
	{
		printf("Error: Could not open one of the files.⛔\n");
		return (1);
	}

	printf("Files opened. ✅ FDs are: %d, %d, %d\n\n", fd1, fd2, fd3);

	// 2. Interleaved Reading Loop
	int j = 1;
	while (j <= lines_to_read)
	{
		printf("--- Round %d ---\n", j);

		// Read from File 1
		line1 = get_next_line(fd1);
		if (line1)
		{
			printf("[✅FD %d]: %s", fd1, line1);
			free(line1);
		}
		else
			printf("[⛔FD %d]: (EOF or Error)\n", fd1);

		// Read from File 2
		line2 = get_next_line(fd2);
		if (line2)
		{
			printf("[✅FD %d]: %s", fd2, line2);
			free(line2);
		}
		else
			printf("[⛔FD %d]: (EOF or Error)\n", fd2);

		// Read from File 3
		line3 = get_next_line(fd3);
		if (line3)
		{
			printf("[✅FD %d]: %s", fd3, line3);
			free(line3);
		}
		else
			printf("[⛔FD %d]: (EOF or Error)\n", fd3);

		printf("\n");
		j++;
	}
	// 3. Clean up
	close(fd1);
	close(fd2);
	close(fd3);
	printf("\n\n---- Test GNL Bonus completed -------\n\n");

	printf("\n--- Test Reading from Stdin (Type text, press Enter) ---\n");
	printf("Press CTRL+D to signal EOF and stop reading.\n");
	// FD 0 is Standard Input
	char	*line0;
	int		fd0;

	fd0 = 0;
	while ((line0 = get_next_line(fd0)) != NULL)
	{
		printf("You typed: %s", line0);
		free(line0);
	}
	close(fd0);
	printf("Stdin test finished.\n");

	return (0);
}
