/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:37:15 by ameine            #+#    #+#             */
/*   Updated: 2025/12/07 18:54:58 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strdup(char *str)
{
	size_t	len;
	char	*duplicate;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (!str)
		return (NULL);
	len = ft_len_2_delim(str, 0);
	duplicate = malloc(len + 1);
	if (!duplicate)
		return (NULL);
	while (i <= len)
		duplicate[i++] = str[j++];
	return (duplicate);
}

void	ft_strlcpy(char *dest, char *src, size_t dest_len)
{
	size_t	i;

	i = 0;
	if (!src || !dest_len)
		return ;
	while (i < dest_len && src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
}

size_t	ft_len_2_delim(char *s, char c)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i] && s[i] != c)
		i++;
	if (c == '\n' && s[i] == c)
		i++;
	return (i);
}

int	ft_strchr(char *str, char c)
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
