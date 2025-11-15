/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:22:20 by ameine            #+#    #+#             */
/*   Updated: 2025/11/15 16:44:30 by ameine           ###   ########.fr       */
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

char	*get_next_line(int fd);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_strtrim_line(char *s, char c, const char dir);
size_t	ft_strlen_plus(char *s, char c);
char	*ft_append_next_buffer(char *BUFF, int fd, char *tmp);
int		ft_strncmp(char *str, char c);
void	ft_strlcpy(char *dest, char const *src, size_t len);

#endif