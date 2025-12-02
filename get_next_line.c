/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lwoo <lwoo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 16:14:47 by lwoo              #+#    #+#             */
/*   Updated: 2025/09/22 23:11:05 by lwoo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

static void	ft_read_file(int fd, char **text)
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
			free(*text);
			*text = NULL;
			free(buffer);
			return ;
		}
		buffer[size] = '\0';
		temp = *text;
		*text = ft_strjoin(temp, buffer);
		free(temp);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	free(buffer);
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
	static char	*text;

	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	if (!text)
		text = ft_strdup("");
	ft_read_file(fd, &text);
	res = ft_get_line(text);
	text = ft_clean_line(text);
	if (!res || res[0] == '\0')
	{
		free(res);
		free(text);
		text = NULL;
		return (NULL);
	}
	return (res);
}
