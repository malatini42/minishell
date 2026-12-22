/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mahautlatinis <mahautlatinis@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/09/19 12:21:58 by malatini          #+#    #+#             */
/*   Updated: 2023/10/13 16:56:28 by mahautlatin      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <errno.h>
# include <sys/wait.h>
# include <sys/time.h>
# include <sys/stat.h>
# include <curses.h>
# include <signal.h>
# include <fcntl.h>
# include <stdbool.h>
# include <string.h>
# include <stdint.h>
# include <limits.h>
# include <termios.h>

# define PROMPT		"\001\033[1;36m\002user@minishell$ \001\033[0m\002"
# define E_CATCHALL	1
# define E_MISUSE	2
# define E_CEXEC	126
# define E_NOTF		127
# define E_INVALID	128
# define E_SIG		130
# define E_OUT		255

# define SYS_MALLOC	"Error during memory allocation.\n"
# define SYS_OPEN	"Can not open the file.\n"
# define SYS_CLOSE	"Error while closing the file.\n"
# define SYS_DUP2D	"Error when using dup2.\n"
# define SYS_EXECVE	"Error when using execve.\n"
# define SYS_WRITE	"Error when writing.\n"
# define SYS_FORK	"Error when forking.\n"
# define SYS_CHDIR	"Error when changing working directory.\n"
# define SYS_PIPE	"Error when piping.\n"
# define M_CMD		": command not found\n"

enum e_r
{
	R_NONE,
	R_INPUT,
	R_OUTPUT,
	RR_INPUT,
	RR_OUTPUT
};

typedef struct s_cmd_elem	t_cmd_elem;
typedef struct s_cmd		t_cmd;
typedef struct s_env_list	t_env_list;
typedef struct s_env_elem	t_env_elem;
typedef struct s_file_elem	t_file_elem;
typedef struct s_file_list	t_file_list;
typedef struct s_parse		t_parse;
typedef struct s_env_var	t_env_var;
typedef struct s_mem		t_mem;

struct			s_env_elem
{
	char		*key;
	char		*value;
	t_env_elem	*next;
	bool		display;
};

struct			s_env_list
{
	t_env_elem	*first;
};

struct			s_file_elem
{
	char		*path;
	int			fd;
	t_file_elem	*next;
	bool		quotes;
	enum e_r	redir_type;
};

struct			s_file_list
{
	t_file_elem	*first;
};

struct			s_cmd_elem
{
	char		**args;
	int			args_len;
	t_file_list	*file;
	t_cmd_elem	*next;
	pid_t		pid;
	enum e_r	redir_type;
	char		*path;
	int			pipe[2];
};

struct			s_cmd
{
	t_cmd_elem	*first;
};

struct	s_parse
{
	int			i;
	t_cmd_elem	*e;
	enum e_r	r_type;
	int			ret;
	bool		error;
};

struct	s_env_var
{
	int		i;
	char	*key;
	char	*value;
	int		j;
	int		k;
};

struct	s_mem
{
	char		*line;
	t_cmd		*cmd;
	char		**buffer;
	char		**env;
	t_env_list	*env_list;
	int			status;
	bool		quotes;
	t_env_list	*temp;
	bool		no_display_temp;
};

bool			check_key(char *str, t_mem *mem);
bool			ft_isalnum(int c);
bool			ft_isdigit(int c);
bool			is_key_char_begin(char c);
bool			is_key_char(char c);
bool			is_redir(char c);
bool			is_sep(char c);
bool			replace_value_in_env(char *key, char *value, t_mem *mem);
bool			spe_case(char c);
char			**add_str_to_tab(t_cmd_elem *elem, char *buffer, t_mem *mem);
char			**ft_env_string_tab(t_env_list *env, t_mem *mem);
char			*copy_in_buffer(char *old_buf, char c, t_mem *mem);
char			*copy_str_in_buf(char *old_buf, char *s1, t_mem *mem);
char			*cpy_key(t_mem *mem, int j);
char			*expand_line(char *l, t_mem *m, int i, char *temp);
char			*find_exec(t_cmd_elem *elem, t_mem *mem);
char			*find_value_in_env(char *k, t_mem *mem);
char			*flatten_env_var(t_env_elem *env, t_mem *mem);
char			*ft_itoa(int n, t_mem *mem);
char			*ft_strchr(char *str, int c);
char			*ft_strcpy(char *dst, const char *src);
char			*ft_strdup(const char *s1, t_mem *mem);
char			*ft_strndup(t_mem *mem, char *str, int i);
char			*isolate_key_from_string(char *str, t_mem *mem);
char			*read_quoted(t_mem *mem, int *pos, t_parse *p);
int				add_key_no_value(char *str, t_mem *mem);
int				append_env_var(char *v, char *old, t_mem *m, t_env_elem *e);
int				check_cmd(t_cmd *cmd);
int				close_all_fds(t_mem *mem);
int				d_err_p_ret(char *error, t_mem *mem, int ret, int fd);
int				d2_err_p_ret(char *error, char *arg, t_mem *mem, int ret);
int				d3_err(char *error, char *arg, t_mem *mem, int ret);
int				d4_err_p_ret(char *error, char *arg, t_mem *mem, int ret);
int				d5_err_p_ret(char *error, char *arg, t_mem *mem, int ret);
int				exec_build(t_cmd_elem *elem, t_mem *mem);
int				exec_process(t_cmd_elem *elem, t_mem *mem);
int				ft_exec_cd(t_cmd_elem *elem, t_mem *mem);
int				ft_exec_echo(t_cmd_elem *e, t_mem *mem);
int				ft_exec_env(t_env_list *env, t_mem *mem);
int				ft_exec_exit(t_cmd_elem *elem, t_mem *mem);
int				ft_exec_export(t_cmd_elem *cmds, t_mem *mem);
int				ft_exec_pwd(t_mem *mem);
int				ft_exec_unset(t_cmd_elem *elem, t_mem *m);
int				ft_execution(t_mem *mem);
int				ft_export_no_arg(t_mem *mem);
int				ft_heredoc(t_file_elem *f, t_mem *m);
int				ft_isalpha(int c);
int				ft_read(char **envp, bool env_set);
int				ft_redirection(t_cmd_elem *elem, t_mem *mem);
int				ft_strcmp(char *s1, char *s2);
int				ft_strlen(char *str);
int				handle_pipe(t_mem *m, t_parse *p);
int				handle_redir(t_mem *m, t_parse *p);
int				is_builtin(char *s);
int				list_env_len(t_env_list *env);
int				loop_for_shell_level(t_mem *mem);
int				main(int argc, char **argv, char **env);
int				parse_line(t_mem *mem);
int				set_redir_type(char *line, int i, t_cmd_elem *elem, t_mem *mem);
int				wait_exec_cmds(t_cmd_elem *elem, t_mem *mem);
t_cmd			*init_cmd(t_mem *mem);
t_cmd_elem		*init_cmd_elem(t_cmd *cmd, t_mem *mem);
t_cmd_elem		*push_cmd(t_cmd *cmd, t_mem *mem);
t_env_elem		*find_key_in_env(char *key, t_mem *mem);
t_env_list		*bubble_sort(t_env_list *cpy);
t_env_list		*cpy_env_list(t_mem *mem);
t_mem			*init_mem(char **envp, bool env_set);
void			*ft_calloc(size_t count, size_t size);
void			*ft_memcpy(void *dest, const void *src, size_t size);
void			*ft_memset(void *dest, int c, size_t len);
void			add_env_var(char *str, t_mem *mem, bool d, bool append);
void			ascii_art(void);
void			define_mem(t_mem *mem, t_cmd *cmd, char *line, char **buffer);
void			end_arg(char **buf, t_cmd_elem *e, t_mem *m, enum e_r *t);
void			expansion_split(t_mem *m, int *i, t_cmd_elem *e, enum e_r *t);
void			failure(int error, t_mem *mem);
void			free_cmd(t_cmd *cmd);
void			free_env_list(t_env_list *list);
void			free_mem_no_exit(t_mem *mem);
void			free_mem(t_mem *mem);
void			free_tab(char **tab);
void			ft_bzero(void *s, size_t n);
void			ft_putstr_fd(char *s, int fd);
void			init_env_list(t_mem *mem, bool env_set);
void			init_env_var(t_env_var *v);
void			print_tab_env(t_env_list *env);
void			push_env_var(char *key, char *value, t_mem *mem);
void			push_file_elem(t_cmd_elem *e, char **buff, bool q, enum e_r t);
void			quote_expand(t_mem *m, int *pos);
void			s_int(int code);
void			set_value_in_env(char *key, char *value, t_mem *mem);
void			sub_add_env_var(char *str, t_env_var *v, t_mem *mem, bool ap);

char			*read_shell_line(char *prompt);
int				prepare_heredocs(t_mem *mem);
void			close_fd(int *fd);
int				run_command(t_cmd_elem *cmd, t_mem *mem);

int				shell_syntax_error(t_mem *mem);

#endif
