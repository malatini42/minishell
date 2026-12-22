/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/19 21:19:10 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:18:08 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

extern volatile sig_atomic_t	g_interrupted;

static int	shell_loop(t_mem *mem)
{
	char	*buffer;
	char	*line;
	t_cmd	*cmd;

	while (true)
	{
		buffer = NULL;
		line = read_shell_line(PROMPT);
		if (g_interrupted)
			mem->status = 130;
		if (!line)
			break ;
		if (isatty(0) && *line)
			add_history(line);
		cmd = init_cmd(mem);
		define_mem(mem, cmd, line, &buffer);
		init_cmd_elem(cmd, mem);
		mem->quotes = false;
		if (parse_line(mem) == 0)
			ft_execution(mem);
		free_mem_no_exit(mem);
	}
	return (mem->status);
}

int	ft_read(char **envp, bool env_set)
{
	t_mem	*mem;
	int		status;

	mem = init_mem(envp, env_set);
	init_env_list(mem, env_set);
	loop_for_shell_level(mem);
	status = shell_loop(mem);
	free_mem(mem);
	return (status);
}

int	main(int argc, char **argv, char **env)
{
	int	status;

	(void)argv;
	if (argc != 1)
		return (2);
	if (isatty(0))
		ascii_art();
	signal(SIGINT, s_int);
	signal(SIGQUIT, SIG_IGN);
	status = ft_read(env, *env != NULL);
	if (isatty(0))
		ft_putstr_fd("exit\n", 1);
	return (status);
}

void	failure(int error, t_mem *mem)
{
	free_mem(mem);
	ft_putstr_fd(SYS_MALLOC, 2);
	exit(error);
}
