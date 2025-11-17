/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:37:15 by ameine            #+#    #+#             */
/*   Updated: 2025/11/17 17:01:54 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

char	*ft_strtrim_line(char *s, char c, const char dir)
{
	char	*trimmed;
	size_t	rest_len;
	size_t	len;

	rest_len = 0;
	if (dir == 'F')
	{
		len = ft_strlen_plus(s, c) + 1;
		trimmed = malloc(len + 1);
		if (!trimmed)
			return (NULL);
		return(ft_strlcpy(trimmed, s, len), trimmed);
	}
	else
	{
		len = ft_strlen_plus(s, '\n');
		rest_len = ft_strlen_plus(s + len + 1, 0);
		trimmed = malloc(rest_len + 1);
		if(!trimmed)
			return NULL;
		ft_strlcpy(trimmed, s + len + 1, rest_len);
		return (trimmed);
	}
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*joined;
	size_t	len;
	size_t s1_len;
	size_t s2_len;
	size_t		i;

	i = 0;
	s1_len = ft_strlen_plus(s1, 0);
	s2_len = ft_strlen_plus(s2, 0);
	len = s1_len + s2_len;
	joined = malloc(len + 1);
	if (!joined)
		return (NULL);
	while (i < s1_len)
	{
		joined[i] = s1[i];
		i++;
	}
	free(s1);
	while(i < len)
	{
		joined[i] = s2[i -s1_len];
		i++;
	}
	joined[len] = '\0';
	return (joined);
}

int	ft_strchr(char *str, char c)
{
	int	i;

	i = 0;
	if(!str)
		return 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}
