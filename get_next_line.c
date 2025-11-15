/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:21:04 by ameine            #+#    #+#             */
/*   Updated: 2025/11/14 14:27:56 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_strlcpy(char *dest, char *src, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len && i++)
		dest[i] = src[i];
}
char	*ft_append_next_buffer(char *BUFF, int fd, char *tmp)
{
	while (1)
	{
		read(fd, BUFF, BUFFER_SIZE);
		if (ft_strncmp(BUFF, '\n'))
			return (ft_strjoin(tmp, BUFF));
	}
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*line;
	char		*tmp;
	static char	*BUFF;

	rest = "";
	tmp = malloc(ft_strlen_plus(rest, 0) + 1);
	ft_strlcpy(tmp, rest, ft_strlen_plus(rest, 0));
	tmp = ft_append_next_buffer(BUFF, fd, tmp);
	line = ft_strtrim_line(tmp, '\n');
	return (line);
}




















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