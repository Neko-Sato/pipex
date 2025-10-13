/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 06:38:18 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/14 02:12:11 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <libft.h>
# include <stddef.h>
# include <sys/wait.h>

// pipex
typedef enum u_input_type
{
	IN_FILE,
	IN_DOCUMENT,
	IN_FD,
}	t_input_type;

typedef struct t_document
{
	const char	*content;
	size_t		size;
}	t_document;

typedef union u_input_value
{
	const char	*filename;
	t_document	document;
	int			fd;
}	t_input_value;

typedef struct s_input
{
	t_input_type	type;
	t_input_value	value;
}	t_input;

typedef enum u_output_type
{
	OUT_OVERWRITE,
	OUT_APPEND,
	OUT_FD,
}	t_output_type;

typedef union u_output_value
{
	const char	*filename;
	int			fd;
}	t_output_value;

typedef struct s_output
{
	t_output_type	type;
	t_output_value	value;
}	t_output;

int			redirect(const t_input *input, const t_output *output);

typedef struct s_exec
{
	char *const		*argv;
	char *const		*envp;
	const t_input	*input;
	const t_output	*output;
	int				close_fd;
}	t_exec;

pid_t		exec(const t_exec *args);

typedef struct s_pipex
{
	char *const *const	*cmds;
	size_t				size;
	const t_input		*input;
	const t_output		*output;
	char *const			*envp;
}	t_pipex;

int			pipex(const t_pipex *args);

// utils
const char	*ft_strsignal(int n);
const char	*ft_getenv(const char *name, char *const *envp);

// main
typedef struct s_var
{
	int			double_angle_brackets;
	t_vector	cmds;
	t_input		input;
	t_output	output;
	t_vector	document;
}				t_var;

int			init(t_var *var, int argc, char **argv, char **envp);
void		deinit(t_var *var, int status);
int			init_input(t_var *var, int argc, char **argv, char **envp);
void		deinit_input(t_var *var);
int			init_output(t_var *var, int argc, char **argv, char **envp);
void		deinit_output(t_var *var);
int			init_cmds(t_var *var, int argc, char **argv, char **envp);
void		deinit_cmds(t_var *var);

void		print_usage(const char *name, int fd);

int			here_doc(t_vector *result, t_istream *is, const char *delimiter,
				const char *prompt);
char		**split_quotes(const char *s, int *error);

#endif
