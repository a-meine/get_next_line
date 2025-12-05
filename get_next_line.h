/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:22:20 by ameine            #+#    #+#             */
/*   Updated: 2025/12/04 13:54:46 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

char	*ft_split(char *line, char *rest);
// char	**ft_splt(char *expand_BUFF);
char	*get_next_line(int fd);
char	*ft_strdup(char *str);
char	*ft_strjoin(char *s1, char *s2);
size_t	ft_strlen_plus(char *s, char c);
char	*ft_append_buffer(char *rest, int fd, char *line);
int		ft_strchr(char *str, char c);
void	ft_strlcpy(char *dest, char const *src, size_t len);
// void	*ft_fail(char *expand_BUFF, char *rest);

#endif