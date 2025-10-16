/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_input.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 22:36:26 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/16 17:44:58 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <string.h>
#include <ft_printf.h>
#include <errno.h>
#include <libft.h>
#include <unistd.h>

static inline int	_here_doc(t_vector *document, const char *delimiter,
		char *const *envp)
{
	int			fd;
	char		buf[1024];
	t_istream	is;

	fd = STDIN_FILENO;
	if (ft_istream_init(&is, &(t_istream_init){
			buf, sizeof(buf), ft__read_fd, &fd}))
	{
		ft_dprintf(STDERR_FILENO, "%s\n", strerror(errno));
		return (1);
	}
	if (here_doc(document, &is, delimiter, ft_getenv("PS2", envp)))
	{
		ft_dprintf(STDERR_FILENO, "%s\n", strerror(errno));
		ft_istream_destroy(&is);
		return (1);
	}
	ft_istream_destroy(&is);
	return (0);
}

int	init_input(t_var *var, int argc, char **argv, char **envp)
{
	(void)argc;
	if (var->double_angle_brackets)
	{
		ft_vector_init(&var->document, sizeof(char), NULL);
		if (_here_doc(&var->document, argv[0], envp))
		{
			ft_vector_destroy(&var->document);
			return (1);
		}
		var->input.type = IN_DOCUMENT;
		var->input.value.document.content = ft_vector_data(&var->document);
		var->input.value.document.size = ft_vector_size(&var->document);
	}
	else
	{
		var->input.type = IN_FILE;
		var->input.value.filename = argv[0];
	}
	return (0);
}

void	deinit_input(t_var *var)
{
	if (var->double_angle_brackets)
		ft_vector_destroy(&var->document);
}
