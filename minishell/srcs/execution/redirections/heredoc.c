/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/25 21:43:48 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:52:58 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	collect(t_file_elem *f, t_mem *mem)
{
	char	*line;
	char	*expanded;

	signal(SIGINT, SIG_DFL);
	while (true)
	{
		line = read_shell_line("> ");
		if (!line)
			return (d_err_p_ret("minishell: unexpected EOF in heredoc\n",
					mem, 0, 2));
		if (!ft_strcmp(line, f->path))
			return (free(line), 0);
		expanded = line;
		if (!f->quotes && ft_strchr(line, '$'))
			expanded = expand_line(line, mem, 0, NULL);
		if (write(f->fd, expanded, ft_strlen(expanded)) != ft_strlen(expanded)
			|| write(f->fd, "\n", 1) != 1)
			return (1);
		if (expanded != line)
			free(expanded);
		free(line);
	}
}

int	ft_heredoc(t_file_elem *f, t_mem *mem)
{
	int		pid;
	int		status;
	char	path[32];

	ft_strcpy(path, "/tmp/minishell-XXXXXX");
	f->fd = mkstemp(path);
	if (f->fd < 0 || unlink(path) < 0)
		return (1);
	pid = fork();
	if (pid == 0)
		exit(collect(f, mem));
	if (pid < 0)
		return (1);
	while (waitpid(pid, &status, 0) < 0)
		if (errno != EINTR)
			return (1);
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	if (lseek(f->fd, 0, SEEK_SET) < 0)
		return (1);
	return (WEXITSTATUS(status));
}

int	prepare_heredocs(t_mem *mem)
{
	t_cmd_elem	*cmd;
	t_file_elem	*file;
	int			status;

	cmd = mem->cmd->first;
	while (cmd)
	{
		file = cmd->file->first;
		while (file)
		{
			if (file->redir_type == RR_INPUT)
			{
				status = ft_heredoc(file, mem);
				if (status)
					return (status);
			}
			file = file->next;
		}
		cmd = cmd->next;
	}
	return (0);
}
