/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:21:04 by ameine            #+#    #+#             */
/*   Updated: 2025/12/07 18:55:23 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	ft_fail(char **line)
{
	free(*line);
	*line = NULL;
}

char	*ft_split_line(char *line, char *rest)
{
	size_t	l_len;
	char	*split;
	size_t	t_len;
	size_t	i;
	size_t	j;

	i = 0;
	t_len = 0;
	l_len = ft_len_2_delim(line, '\n');
	split = malloc(l_len + 1);
	if (!split)
		return (ft_fail(&line), NULL);
	while (i < l_len)
		split[i++] = line[t_len++];
	split[i] = '\0';
	t_len = ft_len_2_delim(line, 0);
	j = 0;
	if (t_len > l_len && line[i])
		while (i <= t_len && j < BUFFER_SIZE)
			rest[j++] = line[i++];
	else
		*rest = '\0';
	ft_fail(&line);
	return (split);
}

char	*ft_strjoin(char *line, char *rest)
{
	char	*joined;
	size_t	len;
	size_t	s1_len;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	s1_len = ft_len_2_delim(line, 0);
	len = s1_len + ft_len_2_delim(rest, 0);
	joined = malloc(len + 1);
	if (!joined)
	{
		return (NULL);
	}
	while (i < s1_len)
		joined[i++] = line[j++];
	j = 0;
	while (i <= len)
		joined[i++] = rest[j++];
	return (joined);
}

char	*ft_append_buffer(char *rest, int fd, char *line)
{
	ssize_t	rv;
	char	*tmp;

	rv = 1;
	while (!ft_strchr(rest, '\n') && rv)
	{
		rv = read(fd, rest, BUFFER_SIZE);
		if (rv < 0)
		{
			*rest = '\0';
			return (ft_fail(&line), NULL);
		}
		if (rv == 0)
		{
			*rest = '\0';
			break ;
		}
		rest[rv] = '\0';
		tmp = ft_strjoin(line, rest);
		if (!tmp)
			return (ft_fail(&line), NULL);
		ft_fail(&line);
		line = tmp;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	rest[1024][BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_strdup(rest[fd]);
	if (!line)
		return (NULL);
	line = ft_append_buffer(rest[fd], fd, line);
	if (!line)
		return ((*rest[fd] = '\0'), NULL);
	if (!*line)
	{
		(*rest[fd] = '\0');
		return (ft_fail(&line), NULL);
	}
	line = ft_split_line(line, rest[fd]);
	if (!line || !*line)
	{
		*rest[fd] = '\0';
		return (ft_fail(&line), NULL);
	}
	return (line);
}
