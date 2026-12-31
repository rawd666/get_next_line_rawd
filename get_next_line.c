/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rawabdal <rawabdal@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 13:50:43 by rawabdal          #+#    #+#             */
/*   Updated: 2026/12/31 17:18:22 by rawabdal         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*get_line(char **line)
{
	int		i;
	char	*newline;

	i = ft_strchr(*line, '\n');
	newline = ft_substr(*line, 0, i + 1);
	free(*line);
	return (newline);
}

static char	*get_remainder(char **line)
{
	int		i;
	char	*remainder;

	i = ft_strchr(*line, '\n');
	if (i == -1)
		return (NULL);
	if ((*line)[i + 1] == '\0')
		return (NULL);
	remainder = ft_substr(*line, i + 1, ft_strlen(*line) - i - 1);
	*line = get_line(line);
	return (remainder);
}

char	*get_next_line(int fd)
{
	int			bytes;
	char		*buffer;
	char		*line;
	static char	*remainder = NULL;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buffer)
		return (NULL);
	line = remainder;
	remainder = NULL;
	buffer[0] = '\0';
	while (ft_strchr(buffer, '\n') == -1)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		line = ft_strjoin(line, buffer);
	}
	remainder = get_remainder(&line);
	free(buffer);
	return (line);
}

/*int main(int argc, char **argv){
    int fd;
    char *line;

    
    fd = open(argv[1], O_RDONLY);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return 1;
}*/
