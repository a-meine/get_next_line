/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:21:04 by ameine            #+#    #+#             */
/*   Updated: 2025/12/05 16:16:53 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_split(char *line, char *rest)
{
	size_t	l_len;
	char	*split;
	size_t	t_len;

	t_len = ft_strlen_plus(line, 0);
	l_len = ft_strlen_plus(line, '\n');
	split = malloc(l_len + 1 + 1);
	if (!split)
		return (free(line), NULL);
	ft_strlcpy(split, line, l_len + 2);
	if (t_len > l_len + 1)
		ft_strlcpy(rest, line + l_len + 1, t_len - l_len);
	else
		*rest = '\0';
	free(line);
	return (split);
}

char	*ft_strjoin(char *line, char *rest)
{
	char	*joined;
	size_t	len;
	size_t	s1_len;
	size_t	s2_len;

	s1_len = ft_strlen_plus(line, 0);
	s2_len = ft_strlen_plus(rest, 0);
	len = s1_len + s2_len;
	joined = malloc(len + 1);
	if (!joined)
	{
		*rest = '\0';
		return (NULL);
	}
	ft_strlcpy(joined, line, s1_len + 1);
	ft_strlcpy(joined + s1_len, rest, s2_len + 1);
	return (joined);
}

char	*ft_append_buffer(char *rest, int fd, char *line)
{
	ssize_t	rv;
	char	*tmp;

	rv = 1;
	while (!ft_strchr(line, '\n') && rv)
	{
		rv = read(fd, rest, BUFFER_SIZE);
		if (rv < 0)
		{
			*rest = '\0';
			return (free(line), NULL);
		}
		if (rv == 0)
		{
			*rest = '\0';
			break ;
		}
		rest[rv] = '\0';
		tmp = ft_strjoin(line, rest);
		if (!tmp)
			return (free(line), NULL);
		free(line);
		line = tmp;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	rest[BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || fd > 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_strdup(rest);
	if (!line)
	{
		return (NULL);
	}
	line = ft_append_buffer(rest, fd, line);
	if (!line || !*line)
	{
		*rest = '\0';
		return (free(line), NULL);
	}
	line = ft_split(line, rest);
	if (!line || !*line)
	{
		*rest = '\0';
		return (free(line), NULL);
	}
	return (line);
}

// #include <stdio.h>
// #include <fcntl.h>
// int     main(int argc, char **argv)
// {
//         int             fd;
//         char    *line = "";
//         int             line_count;

//         if (BUFFER_SIZE <= 0)
//                 return (0);
//         fd = 0;
//         if (argc > 1)
//                 fd = open(argv[1], O_RDONLY);
//         if (fd < 0)
//                 return (1);
//         line_count = 0;
//         while (!line)
//         {
//                 line = get_next_line(fd);
//                 if (line)
//                 	write(1, line, ft_strlen_plus(line, 0));
//                 free(line);
//                 line_count++;
//                 // if (line_count == 10)
//                 //      break;
//         }
//         // if (argc > 1 && fd > 2)
//         // {
//         //         while ((line = get_next_line(fd)) != NULL)
//         //                 free(line);
//         // }
//         // if (fd > 2)
//         close(fd);
//         return (0);
// }
