/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/19 21:40:50 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:26:44 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

volatile sig_atomic_t	g_interrupted;

void	s_int(int code)
{
	(void)code;
	g_interrupted = 1;
	write(2, "\n", 1);
}

static int	refresh_prompt(void)
{
	if (g_interrupted == 1)
	{
		g_interrupted = 2;
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
	return (0);
}

static char	*grow_line(char *line, size_t *capacity)
{
	char	*larger;

	larger = malloc(*capacity * 2);
	if (!larger)
		return (free(line), NULL);
	ft_memcpy(larger, line, *capacity - 1);
	free(line);
	*capacity *= 2;
	return (larger);
}

static char	*script_line(void)
{
	char	*line;
	size_t	len;
	size_t	capacity;
	char	c;

	c = 0;
	len = 0;
	capacity = 128;
	line = malloc(capacity);
	while (line && read(0, &c, 1) == 1)
	{
		if (c == '\n')
			break ;
		if (len + 1 == capacity)
			line = grow_line(line, &capacity);
		if (line)
			line[len++] = c;
	}
	if (!line)
		exit(EXIT_FAILURE);
	if (!len && c != '\n')
		return (free(line), NULL);
	line[len] = 0;
	return (line);
}

char	*read_shell_line(char *prompt)
{
	g_interrupted = 0;
	if (!isatty(0))
		return (script_line());
	rl_catch_signals = 0;
	rl_event_hook = refresh_prompt;
	return (readline(prompt));
}
