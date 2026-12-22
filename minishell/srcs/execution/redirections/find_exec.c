/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/20 17:01:41 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:52:37 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static char	*candidate(char *start, int len, char *name, t_mem *mem)
{
	char	*path;

	if (!len)
		return (ft_strdup(name, mem));
	path = ft_calloc(len + ft_strlen(name) + 2, 1);
	if (!path)
		failure(1, mem);
	ft_memcpy(path, start, len);
	path[len] = '/';
	ft_strcpy(path + len + 1, name);
	return (path);
}

static char	*search_path(char *paths, char *name, t_mem *mem)
{
	char		*path;
	char		*fallback;
	int			len;
	struct stat	info;

	fallback = NULL;
	while (paths)
	{
		len = 0;
		while (paths[len] && paths[len] != ':')
			len++;
		path = candidate(paths, len, name, mem);
		if (!stat(path, &info) && S_ISREG(info.st_mode))
		{
			if (!access(path, X_OK))
				return (free(fallback), path);
			if (!fallback)
				fallback = ft_strdup(path, mem);
		}
		free(path);
		if (!paths[len])
			break ;
		paths += len + 1;
	}
	return (fallback);
}

char	*find_exec(t_cmd_elem *elem, t_mem *mem)
{
	t_env_elem	*paths;
	char		*name;

	name = elem->args[0];
	if (!*name)
		return (NULL);
	paths = find_key_in_env("PATH", mem);
	if (ft_strchr(name, '/') || !paths)
		return (ft_strdup(name, mem));
	return (search_path(paths->value, name, mem));
}
