/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_functions_1.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:20 by zmrabet           #+#    #+#             */
/*   Updated: 2023/03/09 22:03:34 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*ft_strdup(const char *s1)
{
	char	*p;
	char	*s;
	int		i;

	s = (char *)s1;
	i = ft_strlen(s);
	p = (char *)malloc((sizeof(char) * i) + 1);
	if (p == NULL)
		return (NULL);
	i = 0;
	while (s[i] != '\0')
	{
		p[i] = s[i];
		i++;
	}
	p[i] = '\0';
	return (p);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	int		i;
	int		j;
	char	*sone;
	char	*stwo;
	char	*p;

	if (!s1 || !s2)
		return (NULL);
	sone = (char *)s1;
	stwo = (char *)s2;
	i = 0;
	j = 0;
	p = (char *)malloc((ft_strlen(sone) + ft_strlen(stwo)) + 1);
	if (p == NULL)
		return (NULL);
	while (sone[i] != '\0')
	{
		p[i] = sone[i];
		i++;
	}
	while (stwo[j] != '\0')
		p[i++] = stwo[j++];
	p[i] = '\0';
	free((void *)s1);
	return (p);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	i;
	char	*dest;

	i = 0;
	if (!s)
		return (0);
	if (start > ft_strlen(s))
		return (ft_strdup(""));
	if (len > ft_strlen(&s[start]))
		len = ft_strlen(&s[start]);
	dest = (char *)malloc(sizeof(char) * len + 1);
	if (!dest)
		return (0);
	while (s[start] != '\0' && i < len && start <= ft_strlen(s))
	{
		dest[i] = s[start];
		i++;
		start++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*ft_strchr(const char *s, int c)
{
	char	*st;
	char	data;

	st = (char *)s;
	data = (char)c;
	while (*st != data)
	{
		if (*st == '\0')
			return (NULL);
		st++;
	}
	return (st);
}
