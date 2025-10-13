/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 04:40:28 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/14 02:41:13 by hshimizu         ###   ########.fr       */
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

static inline int	_find_cmd_internal(const char *cmd, char *path,
		char **file)
{
	char	*save;
	char	*tmp;
	char	*cand;

	tmp = ft_strtok_r(path, ":", &save);
	while (tmp)
	{
		if (ft_asprintf(&cand, "%s/%s", tmp, cmd) == -1)
		{
			ft_dprintf(STDERR_FILENO, "pipex: %s\n", strerror(errno));
			return (1);
		}
		if (!access(cand, X_OK))
		{
			*file = cand;
			return (0);
		}
		free(cand);
		tmp = ft_strtok_r(NULL, ":", &save);
	}
	return (0);
}

static inline int	_find_cmd(const char *cmd, char *const *envp,
		char **file)
{
	int			ret;
	const char	*path;
	char		*path_cpy;

	path = ft_getenv("PATH", envp);
	if (path && *cmd)
	{
		path_cpy = ft_strdup(path);
		if (!path_cpy)
		{
			ft_dprintf(STDERR_FILENO, "pipex: %s\n", strerror(errno));
			return (1);
		}
		ret = _find_cmd_internal(cmd, path_cpy, file);
		free(path_cpy);
		if (ret)
			return (ret);
	}
	return (0);
}

static inline int	_exec_internal(const t_exec *args, const char *file)
{
	if (redirect(args->input, args->output))
		return (1);
	if (args->close_fd != -1)
		close(args->close_fd);
	execve(file, args->argv, args->envp);
	ft_dprintf(STDERR_FILENO, "pipex: %s: %s\n", strerror(errno), file);
	return (1);
}

static inline int	_exec(const t_exec *args)
{
	int			res;
	char		*tmp;
	const char	*file;

	tmp = NULL;
	if (ft_strchr(args->argv[0], '/'))
		file = args->argv[0];
	else
	{
		res = _find_cmd(args->argv[0], args->envp, &tmp);
		if (res)
			return (res);
		if (!tmp)
		{
			ft_dprintf(STDERR_FILENO, "pipex: command not found: %s\n",
				args->argv[0]);
			return (127);
		}
		file = tmp;
	}
	res = _exec_internal(args, file);
	free(tmp);
	return (res);
}

int	exec(const t_exec *args)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		ft_dprintf(STDERR_FILENO, "pipex: fork: %s\n", strerror(errno));
	else if (pid == 0)
		exit(_exec(args));
	return (pid);
}
