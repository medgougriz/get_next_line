/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgougriz <mgougriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 16:43:19 by mgougriz          #+#    #+#             */
/*   Updated: 2026/11/24 19:26:51 by mgougriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
#define GET_NEXT_LINE_H

#include <stdlib.h>
#include <unistd.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 42 //4096 reding par cash;

#endif

char *ft_strjoin(char *s1, char *s2);
char *get_next_line(int fd);
int ft_find(const char *s, const char c);
char *ft_strnewline(const char *s);
char *ft_newrest(char *s);

#endif
