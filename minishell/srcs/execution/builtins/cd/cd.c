/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/20 15:46:40 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:45:57 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	change_directory(char *path, bool print, t_mem *mem)
{
	char	*old;
	char	*current;

	old = getcwd(NULL, 0);
	if (chdir(path) < 0)
	{
		perror(path);
		free(old);
		return (1);
	}
	current = getcwd(NULL, 0);
	if (old)
		set_value_in_env("OLDPWD", old, mem);
	if (current)
		set_value_in_env("PWD", current, mem);
	free(old);
	free(current);
	if (print)
		return (ft_exec_pwd(mem));
	return (0);
}

int	ft_exec_cd(t_cmd_elem *cmd, t_mem *mem)
{
	char	*path;
	bool	back;
	int		status;

	if (cmd->args_len > 2)
		return (d_err_p_ret("minishell: cd: too many arguments\n", mem, 1, 2));
	back = cmd->args[1] && !ft_strcmp(cmd->args[1], "-");
	if (back)
		path = find_value_in_env("OLDPWD", mem);
	else if (!cmd->args[1])
		path = find_value_in_env("HOME", mem);
	else
		path = ft_strdup(cmd->args[1], mem);
	if (!path && back)
		return (d_err_p_ret("minishell: cd: OLDPWD not set\n", mem, 1, 2));
	if (!path)
		return (d_err_p_ret("minishell: cd: HOME not set\n", mem, 1, 2));
	status = change_directory(path, back, mem);
	free(path);
	return (status);
}
