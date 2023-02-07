/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_functions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/07 11:21:20 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/07 11:21:21 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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
