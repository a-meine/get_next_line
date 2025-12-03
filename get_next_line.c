/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:21:04 by ameine            #+#    #+#             */
/*   Updated: 2025/12/03 13:55:37 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_split(char *line, char *rest)
{
	size_t l_len;
	char	*split;

	l_len = ft_strlen_plus(line, '\n');
	split = malloc(l_len + 2);
	if(!split)
	{
		free(line);
		return NULL;
	}
	ft_strlcpy(split, line, l_len + 2);
	if((l_len && *line && line[l_len + 1]) || line[l_len] == '\n')
	{
		ft_strlcpy(rest, line + l_len + 1, BUFFER_SIZE + 1);
	}
	else
	{
		*rest = '\0';
	}
	free(line);
	return split;
}

char	*ft_strjoin(char *line, char *tmp)
{
	char	*joined;
	size_t	len;
	size_t	s1_len;
	size_t	s2_len;

	s1_len = ft_strlen_plus(line, 0);
	s2_len = ft_strlen_plus(tmp, 0);
	len = s1_len + s2_len;
	joined = malloc(len + 1);
	if (!joined)
	{
		free(line);
		return NULL;
	}
	ft_strlcpy(joined, line, s1_len + 1);
	ft_strlcpy(joined + s1_len, tmp,s2_len + 1);
	if(s1_len > 0)
		free(line);
	return (joined);
}

char	*ft_append_buffer(char *rest, int fd)
{
	ssize_t	rv;
	char	*line = NULL;
	char	*tmp = NULL;

	rv = 1;
	if(*rest)
		line = ft_strdup(rest);
	while (!ft_strchr(line, '\n') && rv)
	{
		tmp = malloc(BUFFER_SIZE + 1);
		rv = read(fd, tmp, BUFFER_SIZE);
		if (rv < 0)
		{
			free(tmp);
			// return(ft_strdup(""));
			return(NULL);
		}
		if (rv == 0)
		{
			free(tmp);
			break ;
		}
		tmp[rv] = '\0';
		line = ft_strjoin(line, tmp);
		free(tmp);
		if(!line)
			return (NULL);
	}
	if(rv)
	{
		if(*line)
			line = ft_split(line, rest);
		else
			return NULL;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static	char	rest[BUFFER_SIZE + 1];
	char			*line;

	if (fd < 0 || fd > 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_append_buffer(rest, fd);
	if(!line || !*line)
		return NULL;
	return (line);
}

// #include <stdio.h>
// #include <fcntl.h>
// int     main(int argc, char **argv)
// {
//         int             fd;
//         char    *line = "hkhjkhkh";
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
