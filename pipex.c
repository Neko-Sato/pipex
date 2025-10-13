/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 06:50:53 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/14 02:59:47 by hshimizu         ###   ########.fr       */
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
	pid_t	tmp;
	int		stat;

	while (1)
	{
		tmp = waitpid(-1, &stat, 0);
		if (tmp == -1)
		{
			if (errno == ECHILD)
				break ;
			else if (errno != EAGAIN)
				ft_dprintf(STDERR_FILENO, "pipex: %s\n", strerror(errno));
		}
		else if (pid == tmp)
			break ;
	}
	if (WIFEXITED(stat))
		return (WEXITSTATUS(stat));
	else if (WIFSIGNALED(stat))
	{
		ft_dprintf(STDERR_FILENO, "pipex: %s\n", ft_strsignal(WTERMSIG(stat)));
		return (WTERMSIG(stat) | 128);
	}
	return (1);
}

static pid_t	_execution(const t_pipex *args, size_t i, int pipe_fd[3])
{
	pid_t	pid;

	pid = exec(&(t_exec){
			args->cmds[i],
			args->envp,
			(const t_input *[]){args->input, &(t_input){IN_FD,
		{.fd = pipe_fd[0]}}}[i != 0],
			(const t_output *[]){args->output, &(t_output){OUT_FD,
		{.fd = pipe_fd[2]}}}[i != args->size - 1],
			pipe_fd[1],
		});
	if (i != 0)
		close(pipe_fd[0]);
	return (pid);
}

int	pipex(const t_pipex *args)
{
	pid_t	pid;
	int		pipe_fd[3];
	size_t	i;

	if (args->size == 0)
		return (0);
	i = 0;
	while (i < args->size - 1)
	{
		if (pipe(&pipe_fd[1]) == -1)
		{
			ft_dprintf(STDERR_FILENO, "pipex: pipe: %s\n", strerror(errno));
			close(pipe_fd[0]);
			return (1);
		}
		_execution(args, i, pipe_fd);
		close(pipe_fd[2]);
		pipe_fd[0] = pipe_fd[1];
		i++;
	}
	pid = _execution(args, i, pipe_fd);
	return (_wait(pid));
}
