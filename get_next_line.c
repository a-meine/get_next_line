/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:21:04 by ameine            #+#    #+#             */
/*   Updated: 2025/12/07 18:20:19 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_fail(char **line)
{
	free(*line);
	*line = NULL;
}

// char	*ft_split_line(char *line, char *rest)
// {
// 	size_t	l_len;
// 	char	*split;
// 	size_t	t_len;

// 	l_len = ft_len_2_delim(line, '\n');
// 	t_len = ft_len_2_delim(line, 0);
// 	split = malloc(l_len + 1 + 1);
// 	if (!split)
// 		return (ft_fail(line), NULL);
// 	ft_strlcpy(split, line, l_len + 1 + 1);
// 	if (t_len > l_len + 1)
// 		ft_strlcpy(rest, (line + l_len + 1), t_len - l_len);
// 	else
// 		*rest = '\0';
// 	ft_fail(line);
// 	return (split);
// }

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
	static char	rest[BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = ft_strdup(rest);
	if (!line)
		return (NULL);
	line = ft_append_buffer(rest, fd, line);
	if (!line)
		return ((*rest = '\0'), NULL);
	if (!*line)
	{
		(*rest = '\0');
		return (ft_fail(&line), NULL);
	}
	line = ft_split_line(line, rest);
	if (!line || !*line)
	{
		*rest = '\0';
		return (ft_fail(&line), NULL);
	}
	return (line);
}

// char	*ft_split_line(char *line, char *rest)
// {
// 	size_t	l_len;
// 	char	*split;
// 	size_t	t_len;
// 	// size_t	i;
// 	// size_t	j;

// 	// i = 0;
// 	t_len = 0;
// 	l_len = ft_len_2_delim(line, '\n');
// 	split = malloc(l_len + 1 + 1);
// 	if (!split)
// 		return (ft_fail(line), NULL);
// 	// while (i <= l_len)
// 	// 	split[i++] = line[t_len++];
// 	ft_strlcpy(split, line, l_len + 2);
// 	// split[i] = '\0';
// 	t_len = ft_len_2_delim(line, 0);
// 	// j = 0;
// 	if (t_len > l_len + 1)
// 	{
// 		// while (i <= t_len && j < BUFFER_SIZE)
// 		// 	rest[j++] = line[i++];
// 		ft_strlcpy(rest, (line + l_len + 1), t_len - l_len);
// 	}
// 	else
// 		*rest = '\0';
// 	ft_fail(line);
// 	return (split);
// }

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
//                 	write(1, line, ft_len_2_delim(line, 0));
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

// #include <stdio.h>
// #include <fcntl.h>

// int main()
// {
// 	char *str;
// 	int fd;

// 	fd = open("1char.txt", O_RDONLY);
// 	if(fd < 0)
// 		return 1;
// 	str = get_next_line(fd);
// 	write(1, str, ft_len_2_delim(str, 0));
// 	free(str);
// 	str = get_next_line(fd);
// 	// if(str)
// 	// {
// 		printf("%s", str);
// 		// free(str);
// 	// }

// 	close(fd);
// 	return (0);
// }