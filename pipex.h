/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 06:38:18 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/12 00:59:14 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stddef.h>
# include <sys/wait.h>

typedef enum u_input_type
{
	IN_FILE,
	IN_DOCUMENT,
	IN_FD,
}					t_input_type;

typedef union u_input_value
{
	char			*filename;
	char			*document;
	int				fd;
}					t_input_value;

typedef struct s_input
{
	t_input_type	type;
	t_input_value	value;
}					t_input;

typedef enum u_output_type
{
	OUT_OVERWRITE,
	OUT_APPEND,
	OUT_FD,
}					t_output_type;

typedef union u_output_value
{
	char			*filename;
	int				fd;
}					t_output_value;

typedef struct s_output
{
	t_output_type	type;
	t_output_value	value;
}					t_output;

typedef struct s_args
{
	char **const	*cmds;
	size_t			size;
	t_input			input;
	t_output		output;
	char *const		*envp;
	char *const		*path;
}					t_args;

typedef struct s_exec
{
	char			**argv;
	char *const		*path;
	char *const		*envp;
	const t_input	*input;
	const t_output	*output;
	int				close_fd;
}					t_exec;

int					pipex(const t_args *args);
const char			*ft_strsignal(int n);
char				*here_doc(const char *delimiter, const char *prompt);
int					redirect(const t_input *input, const t_output *output);
int					open_input(const t_input *input);
int					open_output(const t_output *input);
int					open_document(const char *document);
char				**split_quotes(const char *cmd);
pid_t				exec(const t_exec *var);

#endif
