/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:21:04 by ameine            #+#    #+#             */
/*   Updated: 2025/11/15 18:28:03 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_strlcpy(char *dest, char const *src, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

char	*ft_strdup(char *str)
{
	size_t	len;
	char	*duplicate;

	if (!str)
		return (NULL);
	len = ft_strlen_plus(str, 0);
	duplicate = malloc(len + 1);
	return (ft_strlcpy(duplicate, str, len + 1), duplicate);
}

char	*ft_append_next_buffer(char *rest, int fd, char *tmp)
{
	while (!ft_strncmp(tmp, '\n'))
	{
		read(fd, rest, BUFFER_SIZE);
		tmp = ft_strjoin(tmp, rest);
		if (ft_strncmp(rest, '\n'))
		{
			rest = ft_strtrim_line(rest, '\n', 'F');
			return (tmp);
		}
		tmp = ft_strjoin(tmp, rest);
	}
	return (tmp);
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*line;
	char		*tmp;

	rest = ft_strdup("");
	tmp = malloc(ft_strlen_plus(rest, 0));
	ft_strlcpy(tmp, rest, ft_strlen_plus(rest, 0));
	tmp = ft_append_next_buffer(rest, fd, tmp);
	line = ft_strtrim_line(tmp, '\n', 'B');
	return (line);
}

#include <stdio.h>

int	main(void)
{

	// char *s = "hello word front\nhello world back";
	// if(ft_strncmp(s, '\n'))
	// 	printf("new line found, \nfront of the line is: %s\n back of the line is: %s\n", ft_strtrim_line(s, '\n', 'F'), ft_strtrim_line(s, '\n', 'B'));
	// else
	// printf("no new line found");
	int	fd;
	int i;
	i = 0;
	fd = open("example.txt", O_RDONLY);
	while(i < 3)
	{
		printf("%s\n", get_next_line(fd));
		i++;
	}
}

// // // interesting points:
/*

1. rest = ""; VS rest = strdup("");

*/

// 1. get one BUFF size from read()
// 2. check for \n
// 2.1. if you find if retun the new BUFF string until \n
// 2.2 if you do not find id:
// malloc a varible wityh same size and copy it
// reread one BUFF size from BUFF to read
// check for \n
// and copy the value to

// 1. malloc a huge buffer: BUFF = malloc(huge_number);
// copy the size of read to it
// if \n: get index of it and copy up to it and return: strlcpy("tetrun, BUFF,
// index_of_newline")
// what to do in the next line:
// read agin one BUFF size

// how to realloc

/*
tmp1 = malloc(BUFFER_SZIE);
if it does not find the /n
free(the thing)
tmp2 = malloc(ft_strlen(tmp1) + BUFFER_SZIE);
strlcp(tmp2, tmp1, ft_strlen(tmp1));
read(fd, tmp2 + ft_strlen(tmp1), BUFFER_SIZE);


1. read one buff size
2. strrchr (buff, '\n')
	2.1 if you find it copy the buff to a new one up to the
		/n  --> store the rest --> retur the string
	2.2 else copy the hwole buff to a temp buff aof size BUFFER_SIZE
		+ length of tmep (relalloc) repeat the process


*/

/*

void	get_rest(char *rest, char *BUFF)
{
	size_t	len;
	char	*nl_adderess;

	len = ft_strlen(BUFF);
	nl_adderess = strchr(BUFF, '\n');
	len = ft_strlen(nl_adderess);
	rest = malloc(len);
	ft_strcpy(rest, nl_adderess);
}
char	*get_next_line(int fd)
{
	char	*tmp;
	char	*rest;
	char	line;
	char	BUFF;

	while (1)
	{
		BUFF = malloc(BUFFER_SIZE);
		read(fd, BUFF, BUFFER_SIZE);
		if (strchr(BUFF, '\n'))
		{
			get_rest(rest, BUFF);
			break ;
		}
	}
}
	*/