/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 04:40:28 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/12 00:53:32 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <errno.h>
#include <ft_printf.h>
#include <libft.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static inline int	_find_cmd(const char *cmd, char *const *path, char **file)
{
	char	*tmp;

	while (*path)
	{
		if (**path)
		{
			ft_asprintf(&tmp, "%s/%s", *path, cmd);
			if (!tmp)
			{
				ft_dprintf(STDERR_FILENO, "pipex: %s\n", strerror(errno));
				return (1);
			}
			if (!access(tmp, X_OK))
			{
				*file = tmp;
				return (0);
			}
			free(tmp);
		}
		path++;
	}
	ft_dprintf(STDERR_FILENO, "pipex: command not found: %s\n", cmd);
	return (127);
}

static inline int	_exec(const t_exec *var)
{
	char	*file;

	if (ft_strchr(var->argv[0], '/'))
		file = (char *)var->argv[0];
	else if (_find_cmd(var->argv[0], var->path, &file))
		return (1);
	while (1)
	{
		if (redirect(var->input, var->output))
			break ;
		if (var->close_fd != -1)
			close(var->close_fd);
		execve(file, var->argv, var->envp);
		ft_dprintf(STDERR_FILENO, "pipex: %s: %s\n", strerror(errno), file);
		break ;
	}
	if (file != var->argv[0])
		free(file);
	return (1);
}

pid_t	exec(const t_exec *var)
{
	pid_t	pid;

	pid = fork();
	if (pid)
		return (pid);
	else if (pid == -1)
	{
		ft_dprintf(STDERR_FILENO, "pipex: fork: %s\n", strerror(errno));
		return (-1);
	}
	exit(_exec(var));
}
