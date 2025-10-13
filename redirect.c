/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 22:50:27 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/23 00:03:39 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <errno.h>
#include <fcntl.h>
#include <ft_printf.h>
#include <libft.h>
#include <string.h>
#include <unistd.h>

static inline int	_set_tempfilename(char *name)
{
	int		fd;
	char	*tmp;

	ft_strcpy(name, ".pipex_heredoc_XXXXXX");
	fd = open("/dev/random", O_RDONLY);
	while (1)
	{
		if (read(fd, &name[16], 6) < 6)
		{
			close(fd);
			ft_dprintf(STDERR_FILENO, "pipex:read:%s\n", strerror(errno));
			return (-1);
		}
		tmp = &name[16];
		while (*tmp)
		{
			*tmp = g_ascii_letter[*tmp % sizeof(g_ascii_letter)];
			tmp++;
		}
		if (access(name, F_OK) == -1)
			break ;
	}
	return (0);
}

static inline int	_open_document(const t_document *document)
{
	char	tempfilename[512];
	int		fd;

	if (_set_tempfilename(tempfilename))
		return (-1);
	fd = open(tempfilename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		ft_dprintf(STDERR_FILENO, "pipex:open:%s\n", strerror(errno));
		return (-1);
	}
	write(fd, document->content, document->size);
	close(fd);
	fd = open(tempfilename, O_RDONLY);
	unlink(tempfilename);
	if (fd == -1)
		ft_dprintf(STDERR_FILENO, "pipex:open:%s\n", strerror(errno));
	return (fd);
}

static inline int	_open_input(const t_input *input)
{
	int	fd;

	if (input->type == IN_DOCUMENT)
		fd = _open_document(&input->value.document);
	else if (input->type == IN_FILE)
	{
		fd = open(input->value.filename, O_RDONLY);
		if (fd == -1)
			ft_dprintf(STDERR_FILENO, "%s: %s\n", strerror(errno),
				input->value.filename);
	}
	else
		fd = input->value.fd;
	return (fd);
}

static inline int	_open_output(const t_output *output)
{
	int	fd;
	int	flag;

	if (output->type == OUT_FD)
		return (output->value.fd);
	flag = O_WRONLY | O_CREAT;
	if (output->type == OUT_APPEND)
		flag |= O_APPEND;
	else if (output->type == OUT_OVERWRITE)
		flag |= O_TRUNC;
	fd = open(output->value.filename, flag, 0644);
	if (fd == -1)
		ft_dprintf(STDERR_FILENO, "%s: %s\n", output->value.filename,
			strerror(errno));
	return (fd);
}

int	redirect(const t_input *input, const t_output *output)
{
	int	tmp;

	tmp = _open_input(input);
	if (tmp == -1)
		return (1);
	if (tmp != STDIN_FILENO && dup2(tmp, STDIN_FILENO) == -1)
	{
		ft_dprintf(STDERR_FILENO, "pipex: dup2: %s\n", strerror(errno));
		return (1);
	}
	if (tmp != STDIN_FILENO)
		close(tmp);
	tmp = _open_output(output);
	if (tmp == -1)
		return (1);
	if (tmp != STDOUT_FILENO && dup2(tmp, STDOUT_FILENO) == -1)
	{
		ft_dprintf(STDERR_FILENO, "pipex: dup2: %s\n", strerror(errno));
		return (1);
	}
	if (tmp != STDOUT_FILENO)
		close(tmp);
	return (0);
}
