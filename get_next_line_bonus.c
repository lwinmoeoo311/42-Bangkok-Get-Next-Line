/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lwoo <lwoo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 00:06:37 by lwoo              #+#    #+#             */
/*   Updated: 2025/09/23 19:25:37 by lwoo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_get_line(char *str)
{
	char	*res;
	int		i;

	i = 0;
	if (!str)
		return (NULL);
	while (str[i] && str[i] != '\n')
		i++;
	res = (char *)malloc(i + 2);
	if (!res)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
	{
		res[i] = str[i];
		i++;
	}
	if (str[i] == '\n')
		res[i++] = '\n';
	res[i] = '\0';
	return (res);
}

static char	*ft_read_file(int fd, char *text)
{
	char	*buffer;
	char	*temp;
	ssize_t	size;

	size = 1;
	buffer = (char *)malloc(BUFFER_SIZE + 1);
	while (size > 0)
	{
		size = read(fd, buffer, BUFFER_SIZE);
		if (size == -1)
		{
			free(text);
			text = NULL;
			free(buffer);
			return (NULL);
		}
		buffer[size] = '\0';
		temp = text;
		text = ft_strjoin(temp, buffer);
		free(temp);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	free(buffer);
	return (text);
}

static char	*ft_clean_line(char *text)
{
	int		i;
	int		j;
	char	*str;

	i = 0;
	j = 0;
	if (!text || text[0] == '\0')
	{
		free(text);
		text = NULL;
		return (NULL);
	}
	while (text[i] && text[i] != '\n')
		i++;
	if (text[i] == '\0' && i > 0)
		i--;
	str = (char *)malloc(ft_strlen(text) - i + 1);
	if (!str)
		return (NULL);
	while (text[++i])
		str[j++] = text[i];
	free(text);
	str[j] = '\0';
	return (str);
}

char	*get_next_line(int fd)
{
	char		*res;
	static char	*text[1024];

	if (fd < 0 || BUFFER_SIZE < 1 || fd > 1024)
		return (NULL);
	if (!text[fd])
		text[fd] = ft_strdup("");
	text[fd] = ft_read_file(fd, text[fd]);
	res = ft_get_line(text[fd]);
	text[fd] = ft_clean_line(text[fd]);
	if (!res || res[0] == '\0')
	{
		free(res);
		free(text[fd]);
		text[fd] = NULL;
		return (NULL);
	}
	return (res);
}
