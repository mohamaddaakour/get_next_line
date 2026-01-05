/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaakour <mdaakour@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 08:34:15 by mdaakour          #+#    #+#             */
/*   Updated: 2025/11/17 10:52:31 by mdaakour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *str)
{
	int		i;
	char	*line;

	i = 0;
	if (!str || !str[0])
		return (NULL);
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
	{
		line[i] = str[i];
		i++;
	}
	if (str[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*clean_line(char *str)
{
	int		i;
	char	*rem;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	if (!str[i])
	{
		free(str);
		return (NULL);
	}
	rem = ft_substr(str, i);
	free(str);
	return (rem);
}

char	*read_and_join(int fd, char *str)
{
	char	*buf;
	ssize_t	bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	bytes = 1;
	while (!ft_strchr(str, '\n') && bytes > 0)
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(buf);
			return (str);
		}
		if (bytes == 0)
			break ;
		buf[bytes] = '\0';
		str = ft_strjoin(str, buf);
	}
	free(buf);
	return (str);
}

char	*get_next_line(int fd)
{
	static char	*str;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	str = read_and_join(fd, str);
	if (!str)
		return (NULL);
	line = extract_line(str);
	str = clean_line(str);
	return (line);
}

// #include <stdio.h>
// int main() {
//     int fd = open("test.txt", O_RDONLY);
//     char *line;

//     if (fd < 0)
//         return (1);

//     line = get_next_line(fd);
//     while (line)
//     {
//         printf("%s", line);
//         free(line); // Free each line
//         line = get_next_line(fd);
//     }
//     close(fd);
//     return 0;
// }
