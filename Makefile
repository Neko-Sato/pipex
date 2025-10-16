# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/24 19:05:06 by hshimizu          #+#    #+#              #
#    Updated: 2025/10/16 17:57:46 by hshimizu         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

UNAME_S				:= $(shell uname -s)

NAME 				:= pipex
NAME_DEV 			:= $(NAME)_dev

SRCS				:= \
	main.c \
	init.c \
	init_cmds.c \
	init_input.c \
	init_output.c \
	here_doc.c \
	split_quotes.c \
	utils.c \
	pipex.c \
	exec.c \
	redirect.c \

OUTDIR				:= .out
OBJS				:= $(addprefix $(OUTDIR)/, $(SRCS:.c=.o))
OBJS_DEV			:= $(addprefix $(OUTDIR)/, $(SRCS:.c=_dev.o))
DEPS				:= $(addprefix $(OUTDIR)/, $(SRCS:.c=.d))
DEPS_DEV			:= $(addprefix $(OUTDIR)/, $(SRCS:.c=_dev.d))

CC					:= cc
CFLAGS				:= -Wall -Wextra -Werror -std=c99 -pedantic
CFLAGS				+= -fno-builtin -fno-common
CFLAGS				+= -fPIC -MMD -MP
IDFLAGS				:= -I./libft -I./libftprintf
LDFLAGS				:= -L./libft -L./libftprintf
LIBS				:= -lft -lftprintf -Wl,-rpath,./libft -Wl,-rpath,./libftprintf
LIBS_DEV			:= -lft_dev -lftprintf_dev -Wl,-rpath,./libft -Wl,-rpath,./libftprintf

CFLAGS_OPT			:= -O3 -DNDEBUG
CFLAGS_DEV			:= -g -fsanitize=address
ifneq ($(shell $(CC) --version | grep -i clang),)
CFLAGS_DEV			+= -fstandalone-debug
endif

export LIBFT_PATH	:= $(CURDIR)/libft

.PHONY: all clean fclean re bonus libft libftprintf

all:
ifeq ($(UNAME_S),Linux)
	@$(MAKE) $(NAME) -j $(shell nproc)
else ifeq ($(UNAME_S),Darwin)
	@$(MAKE) $(NAME) -j $(shell sysctl -n hw.ncpu)
else
	@$(MAKE) $(NAME)
endif

bonus: all

$(NAME): CFLAGS += $(CFLAGS_OPT)
$(NAME): $(OBJS) | libft libftprintf
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LIBS)

$(OUTDIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(IDFLAGS) -c $< -o $@

$(NAME_DEV): CFLAGS += $(CFLAGS_DEV)
$(NAME_DEV): $(OBJS_DEV) | libft libftprintf
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LIBS_DEV)

$(OUTDIR)/%_dev.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(IDFLAGS) -c $< -o $@

libft:
	@$(MAKE) -C $@

libftprintf: libft
	@$(MAKE) -C $@

clean:
	$(RM) -r $(OUTDIR)
	@$(MAKE) -C libft fclean
	@$(MAKE) -C libftprintf fclean

fclean: clean
	$(RM) $(NAME) $(NAME_DEV)

re:
	@$(MAKE) fclean
	@$(MAKE)

-include $(DEPS) $(DEPS_DEV)
