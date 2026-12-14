/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgougriz <mgougriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:43:53 by mgougriz          #+#    #+#             */
/*   Updated: 2026/12/14 12:23:49 by mgougriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# ifndef FD_MAX
#  define FD_MAX 1048576
# endif

# undef SIZE

# if FD_MAX <= 0 || FD_MAX > 1048576
#  define SIZE 1
# else
#  define SIZE FD_MAX
# endif

char	*ft_strjoin(char *s1, char *s2);
int		ft_find(const char *s, const char c);
char	*get_next_line(int fd);
size_t	ft_strlen(const char *s);

#endif
