/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 08:28:15 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/10 03:06:07 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <ft_printf.h>
#include <unistd.h>

void	print_usage(const char *name, int fd)
{
	ft_dprintf(fd, "Usage: %s infile cmd1 ... cmdN outfile\n", name);
	ft_dprintf(fd, "Usage: %s here_doc limter cmd1 ... cmdN outfile\n", name);
}

int	init(t_var *var, int argc, char **argv, char **envp)
{
	(void)(argc--, argv++);
	var->double_angle_brackets = 0 < argc && !ft_strcmp(argv[0], "here_doc");
	if (var->double_angle_brackets)
		(void)(argc--, argv++);
	if (argc < 4)
	{
		print_usage("pipex", STDERR_FILENO);
		return (4);
	}
	if (init_input(var, argc, argv, envp))
		return (3);
	if (init_output(var, argc, argv, envp))
		return (2);
	if (init_cmds(var, argc, argv, envp))
		return (1);
	return (0);
}

void	deinit(t_var *var, int status)
{
	if (status < 1)
		deinit_cmds(var);
	if (status < 2)
		deinit_output(var);
	if (status < 3)
		deinit_input(var);
}
