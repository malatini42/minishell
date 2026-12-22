/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_values.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/24 15:08:43 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:56:44 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

char	*find_value_in_env(char *k, t_mem *mem)
{
	t_env_elem	*e;

	e = mem->env_list->first;
	if (!e)
		return (NULL);
	if (!k)
		return (NULL);
	while (e)
	{
		if (e->key)
		{
			if (ft_strcmp(k, e->key) == 0)
				return (ft_strdup(e->value, mem));
		}
		e = e->next;
	}
	return (NULL);
}

void	add_env_var(char *str, t_mem *mem, bool display_option, bool append)
{
	t_env_var	v;

	init_env_var(&v);
	while (str[v.i] && str[v.i] != '=' && str[v.i] != '+')
		v.i++;
	if (append == true)
		v.i++;
	v.key = (char *)malloc(sizeof(char) * (v.i + 1));
	if (!v.key)
		failure(EXIT_FAILURE, mem);
	if (append == true)
		v.i--;
	while (v.j < v.i)
	{
		v.key[v.j] = str[v.j];
		v.j++;
	}
	mem->no_display_temp = display_option;
	sub_add_env_var(str, &v, mem, append);
	return ;
}

bool	replace_value_in_env(char *key, char *value, t_mem *mem)
{
	t_env_elem	*e;

	e = mem->env_list->first;
	if (!e)
		return (FALSE);
	while (e)
	{
		if (ft_strcmp(key, e->key) == 0)
		{
			free(e->value);
			e->value = ft_strdup(value, mem);
			return (TRUE);
		}
		e = e->next;
	}
	return (FALSE);
}

void	set_value_in_env(char *key, char *value, t_mem *mem)
{
	t_env_elem	*elem;

	elem = find_key_in_env(key, mem);
	if (elem)
	{
		replace_value_in_env(key, value, mem);
		elem->display = true;
		return ;
	}
	mem->no_display_temp = true;
	mem->temp = mem->env_list;
	push_env_var(ft_strdup(key, mem), ft_strdup(value, mem), mem);
}

void	init_env_list(t_mem *mem, bool env_set)
{
	int	i;

	mem->env_list = (t_env_list *)malloc(sizeof(t_env_list));
	if (!mem->env_list)
		failure(EXIT_FAILURE, mem);
	mem->env_list->first = NULL;
	i = 0;
	if (env_set)
	{
		while (mem->env[i])
		{
			add_env_var(mem->env[i], mem, true, false);
			i++;
		}
	}
	else
	{
		mem->temp = mem->env_list;
		mem->no_display_temp = true;
		push_env_var(ft_strdup("PWD", mem), getcwd(NULL, 0), mem);
		add_key_no_value("OLDPWD", mem);
	}
}
