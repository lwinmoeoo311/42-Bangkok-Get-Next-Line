/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lwoo <lwoo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 14:39:16 by lwoo              #+#    #+#             */
/*   Updated: 2025/09/23 14:41:21 by lwoo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	if (!s)
		return (0);
	while (s[len])
	{
		len++;
	}
	return (len);
}

char	*ft_strdup(const char *s)
{
	int		i;
	int		s_len;
	char	*res;

	if (!s)
		return (NULL);
	i = 0;
	s_len = ft_strlen(s);
	res = (char *)malloc((s_len + 1) * sizeof(char));
	if (res == NULL)
		return (0);
	while (s[i])
	{
		res[i] = s[i];
		i++;
	}
	res[i] = '\0';
	return (res);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*res;
	int		s_len;
	int		j_len;
	int		i;

	if (!s1 || !s2)
		return (0);
	s_len = ft_strlen(s1);
	j_len = ft_strlen(s2);
	res = (char *)malloc((s_len + j_len + 1) * sizeof(char));
	i = 0;
	while (!res)
		return (0);
	while (s1[i])
	{
		res[i] = (char)s1[i];
		i++;
	}
	while (s2[i - s_len])
	{
		res[i] = (char)s2[i - s_len];
		i++;
	}
	res[i] = '\0';
	return (res);
}

char	*ft_strchr(const char *s, int c)
{
	char	*res;

	if (!s)
		return (0);
	res = (char *) s;
	while (*res)
	{
		if (*res == (unsigned char)c)
			return (res);
		res++;
	}
	if (c == '\0')
		return (res);
	return (0);
}
