/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_main_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/25 17:55:44 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:54:04 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

int	shell_syntax_error(t_mem *mem)
{
	ft_putstr_fd("minishell: syntax error\n", 2);
	mem->status = 2;
	return (-1);
}

int	handle_pipe(t_mem *m, t_parse *p)
{
	end_arg(m->buffer, p->e, m, &p->r_type);
	if (p->r_type != R_NONE || (!p->e->args && !p->e->file->first))
	{
		p->error = true;
		return (-1);
	}
	p->e = push_cmd(m->cmd, m);
	p->i++;
	return (0);
}

int	handle_redir(t_mem *m, t_parse *p)
{
	int	type;

	end_arg(m->buffer, p->e, m, &p->r_type);
	if (p->r_type != R_NONE)
	{
		p->error = true;
		return (-1);
	}
	type = set_redir_type(m->line, p->i, p->e, m);
	if (type < 0)
	{
		p->error = true;
		return (-1);
	}
	p->r_type = type;
	if (type == RR_INPUT || type == RR_OUTPUT)
		p->i++;
	p->i++;
	return (0);
}
