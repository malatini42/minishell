/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/25 20:22:34 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:35:17 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	is_builtin(char *s)
{
	if (s)
	{
		if (!ft_strcmp(s, "echo") || !ft_strcmp(s, "cd")
			|| !ft_strcmp(s, "pwd") || !ft_strcmp(s, "unset")
			|| !ft_strcmp(s, "export") || !ft_strcmp(s, "exit")
			|| !ft_strcmp(s, "env"))
		{
			return (true);
		}
	}
	return (false);
}

int	wait_exec_cmds(t_cmd_elem *elem, t_mem *mem)
{
	int	status;
	int	ret;
	int	result;

	ret = 1;
	while (elem && elem->pid > 0)
	{
		result = waitpid(elem->pid, &status, 0);
		if (result < 0 && errno == EINTR)
			continue ;
		if (result < 0)
			return (d_err_p_ret("minishell: waitpid failed\n", mem, 1, 2));
		if (WIFEXITED(status))
			ret = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			ret = 128 + WTERMSIG(status);
		elem = elem->next;
	}
	if (isatty(0) && ret == 130)
		ft_putstr_fd("\n", 2);
	if (isatty(0) && ret == 131)
		ft_putstr_fd("Quit\n", 2);
	return (ret);
}
