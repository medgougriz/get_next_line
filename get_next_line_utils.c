/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgougriz <mgougriz@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 16:40:23 by mgougriz          #+#    #+#             */
/*   Updated: 2026/11/24 19:25:30 by mgougriz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		i++;
	}
	return (i);
}

char *ft_strdup(const char *s)
{
	char *p;
	size_t	len;

	if (!s)
		return (NULL);
	len = ft_strlen(s);
	p = malloc((len * sizeof(char)) + 1);
	if (!p)
		return (NULL);
	p[len] = '\0';
	while (len != 0)
	{
		len--;
		p[len] = s[len];
	}
	return (p);
}

static char *ft_add(char *p, char *s1, char *s2)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (s1[j])
	{
		p[i] = s1[j];
		i++;
		j++;
	}
	j = 0;
	while (s2[j])
	{
		p[i] = s2[j];
		i++;
		j++;
	}
	p[i] = '\0';
	return (p);
}

char *ft_strjoin(char *s1, char *s2)
{
	size_t	len;
	char *p;

	if (!s1)
		return(ft_strdup(s2));
	if (!s2)
		return(ft_strdup(s1));
	if (!s1 && !s2)
		return (NULL);
	len = ft_strlen(s1) + ft_strlen(s2);
	p = malloc(((len) * sizeof(char) + 1));
	if (!p)
		return (NULL);
	return (ft_add(p, s1, s2));
}
int ft_find(const char *s, const char c)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		if (s[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char *ft_strnewline(const char *s)
{
	char *p;
	size_t	i;
	size_t	j;

	if (!s || s[0] == '\0')
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
	{
		i++;
	}
	if (s[i] == '\n')
		i++;
	p = malloc((i * sizeof(char))+ 1);
	if (!p)
		return (NULL);
	j = 0;
	while (j < i)
	{
		p[j] = s[j];
		j++;
	}
	p[j] = '\0';
	return (p);
}

char *ft_newrest(char *s)
{
	size_t i;
	size_t	len;
	size_t size;
	size_t j;
	char *p;

	if (!s)
		return (NULL);
	i = 0;
	len = ft_strlen(s);
	while (s[i] && s[i] != '\n')
	{
		i++;
	}
	if (s[i] == '\n')
		i++;
	if (s[i] == '\0')
	{
		free(s);
		return (NULL);
	}
	size = len - i;
	p = malloc((size * sizeof(char)) + 1);
	if (!p)
	{
		free(s);
		return (NULL);
	}
	j = 0;
	while (s[i])
	{
		p[j] = s[i];
		i++;
		j++;
	}
	p[j] = '\0';
	free(s);
	return (p);
}
