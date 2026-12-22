/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   shell_level.c									  :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: malatini <malatini@student.42.fr>		  +#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2021/09/22 14:10:29 by malatini		  #+#	#+#			 */
/*   Updated: 2021/09/25 16:37:55 by malatini         ###   ########.fr       */
/*																			*/
/* ************************************************************************** */

#include <minishell.h>

int	loop_for_shell_level(t_mem *mem)
{
	char	*value;
	int		level;
	int		i;

	value = find_value_in_env("SHLVL", mem);
	i = 0;
	level = 0;
	while (value && ft_isdigit(value[i]) && level < 1000)
		level = level * 10 + value[i++] - '0';
	if (level >= 999 || (value && value[i]))
		level = 0;
	free(value);
	value = ft_itoa(level + 1, mem);
	set_value_in_env("SHLVL", value, mem);
	free(value);
	return (1);
}
