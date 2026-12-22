/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_sub.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/25 20:26:32 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:33:55 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	exec_process(t_cmd_elem *elem, t_mem *mem)
{
	struct stat	info;
	char		**env;
	int			error;

	elem->path = find_exec(elem, mem);
	if (!elem->path)
		return (d3_err(M_CMD, elem->args[0], mem, 127));
	if (stat(elem->path, &info) == 0 && S_ISDIR(info.st_mode))
		return (d3_err(": Is a directory\n", elem->args[0], mem, 126));
	env = ft_env_string_tab(mem->env_list, mem);
	execve(elem->path, elem->args, env);
	error = errno;
	free_tab(env);
	if (error == ENOENT || error == ENOTDIR)
		return (d3_err(": No such file or directory\n",
				elem->args[0], mem, 127));
	return (d3_err(": Permission denied\n", elem->args[0], mem, 126));
}

int	run_command(t_cmd_elem *cmd, t_mem *mem)
{
	int	status;

	status = ft_redirection(cmd, mem);
	close_all_fds(mem);
	if (status || !cmd->args)
		return (status);
	if (is_builtin(cmd->args[0]))
		return (exec_build(cmd, mem));
	return (exec_process(cmd, mem));
}
