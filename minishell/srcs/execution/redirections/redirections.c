/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/20 16:06:30 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:53:14 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	open_redirection(t_file_elem *file)
{
	if (file->redir_type == R_INPUT)
		return (open(file->path, O_RDONLY));
	if (file->redir_type == R_OUTPUT)
		return (open(file->path, O_WRONLY | O_CREAT | O_TRUNC, 0666));
	if (file->redir_type == RR_OUTPUT)
		return (open(file->path, O_WRONLY | O_CREAT | O_APPEND, 0666));
	return (file->fd);
}

int	ft_redirection(t_cmd_elem *elem, t_mem *mem)
{
	t_file_elem	*file;
	int			target;

	file = elem->file->first;
	while (file)
	{
		target = 0;
		if (file->redir_type == R_OUTPUT || file->redir_type == RR_OUTPUT)
			target = 1;
		file->fd = open_redirection(file);
		if (file->fd < 0 || dup2(file->fd, target) < 0)
		{
			perror(file->path);
			mem->status = 1;
			return (1);
		}
		close_fd(&file->fd);
		file = file->next;
	}
	return (0);
}
