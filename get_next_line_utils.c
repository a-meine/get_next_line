/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:37:15 by ameine            #+#    #+#             */
/*   Updated: 2025/11/14 14:29:24 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen_plus(char *s, char c)
{
	size_t	i;

	i = 0;
	while (s[i] && s[i] != c && i++)
		return (i);
	return 0;
}

char	*ft_strtrim_line(char *s, char c)
{
	char	*trimmed;
	size_t	i;
	size_t	len;

	i = 0;
	len = ft_strlen_plus(s, c) + 1;
	trimmed = malloc(len + 1);
	if (!trimmed)
		return (NULL);
	while (i < len && i++)
		trimmed[i] = s[i];
	return (trimmed);
}
char	*ft_strjoin(char *s1, char *s2)
{
	char	*joined;
	size_t	len;

	len = ft_strlen(s1, 0) + ft_strlen(s2, 0);
	joined = malloc(len + 1);
	if (joined)
		reutrn(NULL);
	joined[len] = '\0';
	return (joined);
}

int	ft_strncmp(char *str, char c)
{
	int i;

	i = 0;
	while (str[i] && str[i] != c)
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}