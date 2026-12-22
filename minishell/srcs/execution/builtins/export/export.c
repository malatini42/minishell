/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/20 16:01:17 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:50:11 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

bool	check_key(char *str, t_mem *mem)
{
	int	i;

	i = 0;
	if (is_key_char_begin(*str))
	{
		while (is_key_char(str[i]))
			i++;
		if (!str[i] || str[i] == '=' || (str[i] == '+' && str[i + 1] == '='))
			return (true);
	}
	d5_err_p_ret("': not a valid identifier\n", str, mem, 1);
	return (false);
}

static void	assign(char *arg, t_mem *mem)
{
	char		*key;
	char		*value;
	t_env_elem	*elem;

	value = ft_strchr(arg, '=');
	if (!value)
	{
		add_key_no_value(arg, mem);
		return ;
	}
	key = isolate_key_from_string(arg, mem);
	elem = find_key_in_env(key, mem);
	if (elem && elem->value && value[-1] == '+')
		append_env_var(value + 1, elem->value, mem, elem);
	else
		set_value_in_env(key, value + 1, mem);
	free(key);
}

int	ft_exec_export(t_cmd_elem *cmd, t_mem *mem)
{
	int	i;
	int	status;

	if (cmd->args_len == 1)
		return (ft_export_no_arg(mem));
	status = 0;
	i = 0;
	while (cmd->args[++i])
	{
		if (check_key(cmd->args[i], mem))
			assign(cmd->args[i], mem);
		else
			status = 1;
	}
	return (status);
}
