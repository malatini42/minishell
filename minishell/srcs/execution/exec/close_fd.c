/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_fd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/23 12:28:10 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 15:32:58 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

void	close_fd(int *fd)
{
	if (*fd >= 0)
		close(*fd);
	*fd = -1;
}

int	close_all_fds(t_mem *mem)
{
	t_cmd_elem	*cmd;
	t_file_elem	*file;

	cmd = mem->cmd->first;
	while (cmd)
	{
		file = cmd->file->first;
		while (file)
		{
			close_fd(&file->fd);
			file = file->next;
		}
		cmd = cmd->next;
	}
	return (0);
}
