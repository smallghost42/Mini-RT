/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: trazanad <trazanad@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/22 07:56:32 by ferafano          #+#    #+#             */
/*   Updated: 2025/02/04 12:45:12 by trazanad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen1(const char *s)
{
	size_t	len;

	if (!s)
		return (0);
	if (s[0] == 0)
		return (0);
	len = 0;
	while (s[len])
		len++;
	return (len);
}

char	*ft_read(int fd, char *buffer, char *buf_handler, int Buff)
{
	int		x;
	char	*temp;

	x = 1;
	while (x != '\0')
	{
		x = read(fd, buffer, Buff);
		if (x == -1)
			return (NULL);
		else if (x == 0)
			break ;
		buffer[x] = '\0';
		if (buf_handler == NULL)
			buf_handler = ft_add_null();
		temp = buf_handler;
		buf_handler = ft_join(temp, buffer);
		free(temp);
		temp = NULL;
		if (ft_is_new_line(buffer))
			break ;
	}
	return (buf_handler);
}

char	*ft_copy_nl(char *line)
{
	size_t	index;
	char	*handler;

	index = 0;
	while (line[index] != '\n' && line[index] != '\0')
		index++;
	if (line[index] == '\0')
		return (NULL);
	handler = ft_substr1(line, index + 1, ft_strlen1(line) - index);
	if (*handler == '\0')
	{
		free(handler);
		handler = NULL;
	}
	line[index + 1] = '\0';
	return (handler);
}

char	*get_next_line(int fd)
{
	char		*line;
	char		*buffer;
	int			_buff;
	static char	*buf_handler = NULL;

	_buff = 1;
	if (fd < 0 || _buff <= 0)
		return (NULL);
	buffer = malloc(sizeof(char) * (_buff + 1));
	if (buffer == NULL)
		return (NULL);
	line = ft_read(fd, buffer, buf_handler, _buff);
	free(buffer);
	buffer = NULL;
	if (line == NULL)
		return (NULL);
	buf_handler = ft_copy_nl(line);
	return (line);
}
