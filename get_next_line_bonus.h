/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ameine <ameine@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 22:22:20 by ameine            #+#    #+#             */
/*   Updated: 2025/12/08 09:04:39 by ameine           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# ifndef FD_MAX
#  define FD_MAX 1024
# endif

void	ft_fail(char **line);
char	*ft_split_line(char *line, char *rest);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_append_buffer(char *rest, int fd, char *line);
char	*get_next_line(int fd);
char	*ft_strdup(char *str);
size_t	ft_len_2_delim(char *s, char c);
int		ft_strchr(char *str, char c);
void	ft_free(char **rest);

#endif