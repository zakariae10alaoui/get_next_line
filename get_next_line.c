/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zel-alao <zel-alao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 10:53:01 by zel-alao          #+#    #+#             */
/*   Updated: 2025/12/15 15:46:12 by zel-alao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*read_to_holder(int fd, char *holder)
{
	char	*buffer;
	char	*temp;
	ssize_t	read_bytes;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	read_bytes = 1;
	while (read_bytes > 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
			return (free(buffer), NULL);
		if (read_bytes == 0)
			break ;
		buffer[read_bytes] = '\0';
		temp = ft_strjoin(holder, buffer);
		if (!temp)
			return (free(buffer), NULL);
		free(holder);
		holder = temp;
		if (ft_strchr(holder, '\n'))
			break ;
	}
	return (free(buffer), holder);
}

char	*extract_from_holder(char **holder)
{
	char	*line;
	char	*temp;
	size_t	i;

	i = 0;
	while ((*holder)[i] && (*holder)[i] != '\n')
		i++;
	if ((*holder)[i] == '\n')
	{
		line = ft_substr(*holder, 0, i + 1);
		temp = ft_substr(*holder, i + 1, ft_strlen(*holder) - (i + 1));
		free(*holder);
		*holder = temp;
	}
	else
	{
		line = ft_substr(*holder, 0, i);
		free(*holder);
		*holder = NULL;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*holder;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	holder = read_to_holder(fd, holder);
	if (!holder)
		return (NULL);
	if (!holder[0])
	{
		free(holder);
		holder = NULL;
		return (NULL);
	}
	line = extract_from_holder(&holder);
	return (line);
}
