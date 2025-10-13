/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_cmds.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 22:36:26 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/14 02:49:48 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <string.h>
#include <errno.h>
#include <ft_printf.h>
#include <unistd.h>

static void	_release_cmd(char **cmd)
{
	char	**tmp;

	tmp = cmd;
	while (*tmp)
		free(*tmp++);
	free(cmd);
}

static inline int	_internal(char ***res, char **cmds, size_t size)
{
	size_t	i;
	int		error;

	error = 0;
	i = 0;
	while (i < size)
	{
		res[i] = split_quotes(cmds[i], &error);
		if (!res[i])
		{
			if (error)
				ft_dprintf(STDERR_FILENO, "parse error: %s\n", cmds[i]);
			else
				ft_dprintf(STDERR_FILENO, "%s\n", strerror(errno));
			while (i)
				_release_cmd(res[--i]);
			return (1);
		}
		i++;
	}
	return (0);
}

int	init_cmds(t_var *var, int argc, char **argv, char **envp)
{
	(void)envp;
	ft_vector_init(&var->cmds, sizeof(char **), NULL);
	if (ft_vector_resize(&var->cmds, argc - 2))
	{
		ft_dprintf(STDERR_FILENO, "%s\n", strerror(errno));
		return (1);
	}
	if (_internal(ft_vector_data(&var->cmds), &argv[1],
			ft_vector_size(&var->cmds)))
	{
		ft_vector_destroy(&var->cmds);
		return (1);
	}
	return (0);
}

void	deinit_cmds(t_var *var)
{
	size_t	i;
	char	***cmds;

	cmds = ft_vector_data(&var->cmds);
	i = ft_vector_size(&var->cmds);
	while (i)
		_release_cmd(cmds[--i]);
	ft_vector_destroy(&var->cmds);
}
