SRC := ./srcs/main/main.c \
	./srcs/parsing/parse_main.c \
	./srcs/parsing/init.c \
	./srcs/parsing/parse_sub.c \
	./srcs/parsing/parsing_utils.c \
	./srcs/parsing/parsing_utils1.c \
	./srcs/parsing/parsing_utils2.c \
	./srcs/parsing/parse_main_utils.c \
	./srcs/parsing/parse_errors.c \
	./srcs/execution/builtins/cd/cd.c \
	./srcs/execution/builtins/echo/echo.c \
	./srcs/execution/builtins/env/env.c \
	./srcs/execution/builtins/pwd/pwd.c \
	./srcs/execution/builtins/exit/exit.c \
	./srcs/execution/builtins/unset/unset.c \
	./srcs/execution/builtins/export/export.c \
	./srcs/execution/builtins/export/export_display.c \
	./srcs/execution/builtins/export/export_expand.c \
	./srcs/execution/builtins/export/export_sort.c \
	./srcs/execution/redirections/heredoc.c \
	./srcs/execution/redirections/find_exec.c \
	./srcs/execution/redirections/redirections.c \
	./srcs/execution/exec/execution.c \
	./srcs/execution/exec/execution_utils.c \
	./srcs/execution/exec/execution_sub.c \
	./srcs/execution/exec/exec_builtins.c \
	./srcs/execution/exec/exec_env.c \
	./srcs/execution/exec/close_fd.c \
	./srcs/execution/exec/set_path.c \
	./srcs/utils/error/error.c \
	./srcs/utils/signals/signals.c \
	./srcs/utils/basics/is_redirection.c \
	./srcs/utils/basics/basics.c \
	./srcs/utils/basics/split.c \
	./srcs/utils/basics/itoa.c \
	./srcs/utils/display/ascii_art.c \
	./srcs/utils/free/free_struct.c \
	./srcs/utils/free/free_struct_elem.c \
	./srcs/utils/env/env_init.c \
	./srcs/utils/env/env_keys.c \
	./srcs/utils/env/env_values.c \
	./srcs/utils/env/shell_level.c \
	./srcs/utils/codes/return_codes.c \
	./srcs/utils/codes/return_codes_list.c

HEAD := ./includes
OBJS := $(SRC:.c=.o)
INCLUDES := $(wildcard $(HEAD)/*.h)
NAME := minishell

CC ?= cc
CPPFLAGS += -I$(HEAD)
CFLAGS ?= -Wall -Wextra -Werror
LDFLAGS ?=
LDLIBS ?= -lreadline -lncurses
RM ?= rm -f

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

%.o: %.c $(INCLUDES)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

readline:
	@echo "Install the system Readline development package for your OS."

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re readline
