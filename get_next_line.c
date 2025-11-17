/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:21:04 by ameine            #+#    #+#             */
/*   Updated: 2025/11/17 17:12:58 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_strlcpy(char *dest, char const *src, size_t len)
{
	size_t	i;

	i = 0;
	if(!src || !len)
	{
		*dest = '\0';
		return;
	}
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
	if(!duplicate)
		return NULL;
	return (ft_strlcpy(duplicate, str, len + 1), duplicate);
}

char	*ft_append_buffer(char *rest, int fd, char *expand_BUFF)
{
	ssize_t rv;
	char 	*tmp;

	rv = 1;
	while (!ft_strchr(expand_BUFF, '\n') && rv > 0 && fd >= 0)
	{
		tmp = malloc(BUFFER_SIZE + 1);
		if(!tmp)
			return (ft_fail(expand_BUFF, rest));
		rv = read(fd, tmp, BUFFER_SIZE);
		if(rv < 0)
			return NULL;
		tmp[rv] = '\0';
		expand_BUFF = ft_strjoin(expand_BUFF, tmp);
		free(tmp);
	}
	return (expand_BUFF);
}

void *ft_fail(char *expand_BUFF, char *rest)
{
	free(expand_BUFF);
	free(rest);
	return (NULL);
}
char	*get_next_line(int fd)
{
	static char		*rest;
	char			*line;
	char			*expand_BUFF;

	if(fd < 0)
		return NULL;
	if(rest)
	{
		expand_BUFF = ft_strdup(rest);
		if(!expand_BUFF)
			return NULL;
	}
	else
	{
		expand_BUFF = ft_strdup("");
		if(!expand_BUFF)
			return NULL;
	}
	expand_BUFF = ft_append_buffer(rest, fd, expand_BUFF);
	if(!expand_BUFF)
		return(free(rest), NULL);
	line = ft_strtrim_line(expand_BUFF, '\n', 'F');
	if(!line)
		return (ft_fail(expand_BUFF, rest));
	rest = ft_strtrim_line(expand_BUFF, '\n', 'B');
	if(!rest || !*rest)
		return (ft_fail(expand_BUFF, rest));
	free(expand_BUFF);
	return (line);
}

// #include <stdio.h>

// int	main(void)
// {

// 	int	fd;
// 	int i;
// 	i = 0;
// 	fd = open("get_next_line.c", O_RDONLY);
// 	while(i < 90)
// 	{
// 		printf("%s", get_next_line(fd));
// 		i++;
// 	}
// }



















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
BUFF1 = malloc(BUFFER_SZIE);
if it does not find the /n
free(the thing)
BUFF2 = malloc(ft_strlen(BUFF1) + BUFFER_SZIE);
strlcp(BUFF2, BUFF1, ft_strlen(BUFF1));
read(fd, BUFF2 + ft_strlen(BUFF1), BUFFER_SIZE);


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
	char	*BUFF;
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