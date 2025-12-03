/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:37:15 by ameine            #+#    #+#             */
/*   Updated: 2025/11/27 20:19:06 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_strlcpy(char *dest, char const *src, size_t len)
{
	size_t	i;

	i = 0;
	if (!src || !len)
	{
		*dest = '\0';
		return ;
	}
	while (i < (len - 1) && src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

char *ft_strdup(char *str)
{
     size_t  len;
     char    *duplicate;

     if (!str)
             return (NULL);
     len = ft_strlen_plus(str, 0);
     duplicate = malloc(len + 1);
     if (!duplicate)
		return (NULL);
     return (ft_strlcpy(duplicate, str, len + 1), duplicate);
}

size_t	ft_strlen_plus(char *s, char c)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i] && s[i] != c)
		i++;
	return (i);
}

int		ft_strchr(char *str, char c)
{
	int	i;

	i = 0;
	if (!str)
	return (0);
	while (str[i])
	{
		if (str[i] == c)
		return (1);
		i++;
	}
	return (0);
}
