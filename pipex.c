/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 06:50:53 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/12 01:38:57 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <errno.h>
#include <ft_printf.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static inline int	_wait(pid_t pid)
{
	int		stat;
	pid_t	tmp;

	while (1)
	{
		tmp = waitpid(-1, &stat, 0);
		if (tmp == -1)
			continue ;
		if (tmp == pid)
			break ;
	}
	if (WIFEXITED(stat))
		return (WEXITSTATUS(stat));
	else if (WIFSIGNALED(stat))
	{
		ft_dprintf(STDERR_FILENO, "%s\n", ft_strsignal(WTERMSIG(stat)));
		return (WTERMSIG(stat) | 128);
	}
	return (0);
}

static pid_t	_execution(const t_args *args, size_t i, int pipe_fd[3],
		int fisrt_last)
{
	pid_t	pid;

	pid = exec(&(t_exec){
			args->cmds[i],
			args->path,
			args->envp,
			(const t_input *[]){&args->input, &(t_input){IN_FD,
		{.fd = pipe_fd[0]}}}[fisrt_last != 1],
			(const t_output *[]){&args->output, &(t_output){OUT_FD,
		{.fd = pipe_fd[2]}}}[fisrt_last != -1],
			pipe_fd[1],
		});
	if (i != 0)
		close(pipe_fd[0]);
	return (pid);
}

int	pipex(const t_args *args)
{
	int		pipe_fd[3];
	pid_t	pid;
	size_t	i;

	if (args->size == 0)
		return (0);
	i = 0;
	while (i + 1 < args->size)
	{
		if (pipe(&pipe_fd[1]) == -1)
		{
			ft_dprintf(STDERR_FILENO, "pipex: pipe: %s\n", strerror(errno));
			close(pipe_fd[0]);
			return (-1);
		}
		pid = _execution(args, i, pipe_fd, i == 0);
		close(pipe_fd[2]);
		pipe_fd[0] = pipe_fd[1];
		i++;
	}
	pid = _execution(args, i, pipe_fd, -1);
	return (_wait(pid));
}
