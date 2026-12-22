/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/20 16:04:00 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:35:43 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	parent_builtin(t_cmd_elem *cmd, t_mem *mem)
{
	int	input;
	int	output;
	int	status;

	input = dup(0);
	output = dup(1);
	if (input < 0 || output < 0)
		status = d_err_p_ret(SYS_OPEN, mem, 1, 2);
	else
		status = run_command(cmd, mem);
	if (input >= 0)
		dup2(input, 0);
	if (output >= 0)
		dup2(output, 1);
	close_fd(&input);
	close_fd(&output);
	return (status);
}

static void	child(t_cmd_elem *cmd, t_mem *mem, int input)
{
	int	status;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	signal(SIGPIPE, SIG_DFL);
	if ((input >= 0 && dup2(input, 0) < 0)
		|| (cmd->next && dup2(cmd->pipe[1], 1) < 0))
		exit(1);
	close_fd(&input);
	close_fd(&cmd->pipe[0]);
	close_fd(&cmd->pipe[1]);
	status = run_command(cmd, mem);
	free_mem(mem);
	exit(status);
}

static int	start_pipeline(t_mem *mem)
{
	t_cmd_elem	*cmd;
	int			input;

	input = -1;
	cmd = mem->cmd->first;
	while (cmd)
	{
		if (cmd->next && pipe(cmd->pipe) < 0)
			return (close_fd(&input), d_err_p_ret(SYS_PIPE, mem, 1, 2));
		cmd->pid = fork();
		if (cmd->pid == 0)
			child(cmd, mem, input);
		close_fd(&input);
		close_fd(&cmd->pipe[1]);
		input = cmd->pipe[0];
		if (cmd->pid < 0)
			return (close_fd(&input), d_err_p_ret(SYS_FORK, mem, 1, 2));
		cmd = cmd->next;
	}
	return (0);
}

int	ft_execution(t_mem *mem)
{
	t_cmd_elem	*cmd;
	int			status;

	cmd = mem->cmd->first;
	signal(SIGINT, SIG_IGN);
	status = prepare_heredocs(mem);
	if (!status && !cmd->next && (!cmd->args || is_builtin(cmd->args[0])))
		status = parent_builtin(cmd, mem);
	else if (!status)
	{
		status = start_pipeline(mem);
		if (!status)
			status = wait_exec_cmds(cmd, mem);
		else
			wait_exec_cmds(cmd, mem);
	}
	close_all_fds(mem);
	signal(SIGINT, s_int);
	mem->status = status;
	return (status);
}
