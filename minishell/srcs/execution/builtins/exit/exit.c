/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/20 15:47:44 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:30:43 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static bool	exit_number(char *arg, int *status)
{
	unsigned long long	value;
	unsigned long long	limit;
	bool				negative;

	while (*arg == ' ' || *arg == '\t')
		arg++;
	negative = *arg == '-';
	if (negative || *arg == '+')
		arg++;
	if (!ft_isdigit(*arg))
		return (false);
	limit = (unsigned long long)LLONG_MAX + negative;
	value = 0;
	while (ft_isdigit(*arg))
	{
		if (value > (limit - (*arg - '0')) / 10)
			return (false);
		value = value * 10 + (*arg++ - '0');
	}
	while (*arg == ' ' || *arg == '\t')
		arg++;
	if (negative)
		value = 0 - value;
	*status = (unsigned char)value;
	return (!*arg);
}

int	ft_exec_exit(t_cmd_elem *cmd, t_mem *mem)
{
	int	status;

	status = mem->status;
	if (isatty(0) && !mem->cmd->first->next)
		ft_putstr_fd("exit\n", 2);
	if (cmd->args[1] && !exit_number(cmd->args[1], &status))
		status = d4_err_p_ret(": numeric argument required\n",
				cmd->args[1], mem, 2);
	else if (cmd->args_len > 2)
		return (d_err_p_ret("minishell: exit: too many arguments\n",
				mem, 1, 2));
	free_mem(mem);
	exit(status);
}
