/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbabu <mbabu@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 22:21:17 by mbabu             #+#    #+#             */
/*   Updated: 2026/03/20 21:30:52 by mbabu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*stack_read(int fd, char *stack)
{
	char	*buf;
	ssize_t	read_bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	read_bytes = 1;
	while ((stack == NULL || !ft_strchr(stack, '\n')) && read_bytes > 0)
	{
		read_bytes = read(fd, buf, BUFFER_SIZE);
		if (read_bytes < 0)
		{
			free(buf);
			free(stack);
			return (NULL);
		}
		buf[read_bytes] = '\0';
		stack = ft_strjoin(stack, buf);
		if (!stack)
		{
			return (NULL);
		}
	}
	free(buf);
	return (stack);
}

static char	*cut_line(char *stack)
{
	int	i;

	if (!stack || !stack[0])
		return (NULL);
	i = 0;
	while (stack[i] && stack[i] != '\n')
		i++;
	if (stack[i] == '\n')
		i++;
	return (ft_substr(stack, 0, i));
}

static char	*reload_stack(char *stack)
{
	int		i;
	char	*new_stack;

	if (!stack)
		return (NULL);
	i = 0;
	while (stack[i] && stack[i] != '\n')
		i++;
	if (!stack[i])
	{
		free(stack);
		return (NULL);
	}
	new_stack = ft_substr(stack, i + 1, ft_strlen(stack) - i - 1);
	free(stack);
	return (new_stack);
}

char	*get_next_line(int fd)
{
	static char	*stack;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stack = stack_read(fd, stack);
	if (!stack || stack[0] == '\0')
	{
		free(stack);
		stack = NULL;
		return (NULL);
	}
	line = cut_line(stack);
	stack = reload_stack(stack);
	return (line);
}
