/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_display.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/24 15:12:44 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:47:23 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	ft_putstr_fd_escape(char *str, int fd)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '"')
			write(fd, "\\", 1);
		write(fd, &str[i], 1);
		i++;
	}
	return ;
}

void	ft_print_tab_env_export(t_env_list *env)
{
	t_env_elem	*elem;

	elem = env->first;
	while (elem)
	{
		if (ft_strcmp(elem->key, "_"))
		{
			if (elem->value)
			{
				ft_putstr_fd("declare -x ", 1);
				ft_putstr_fd(elem->key, 1);
				ft_putstr_fd("=\"", 1);
				ft_putstr_fd_escape(elem->value, 1);
				ft_putstr_fd("\"\n", 1);
			}
			else
			{
				ft_putstr_fd("declare -x ", 1);
				ft_putstr_fd(elem->key, 1);
				ft_putstr_fd("\n", 1);
			}
		}
		elem = elem->next;
	}
	return ;
}

int	ft_export_no_arg(t_mem *mem)
{
	int			ret;
	t_env_list	*cpy;

	ret = 0;
	cpy = cpy_env_list(mem);
	if (!cpy)
		return (0);
	bubble_sort(cpy);
	ft_print_tab_env_export(cpy);
	free_env_list(cpy);
	return (ret);
}
