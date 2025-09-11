/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 23:45:56 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/11 23:56:59 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <fcntl.h>
#include <ft_printf.h>
#include <libft.h>
#include <unistd.h>

static inline int	_internal(const char *delimiter, const char *prompt,
		t_vector *res, t_istream *stdin)
{
	const size_t	delimiter_len = ft_strlen(delimiter);
	char			*line;
	size_t			n;
	ssize_t			size;
	size_t			pos;

	while (1)
	{
		if (prompt)
			ft_dprintf(STDERR_FILENO, "%s", prompt);
		size = ft_istream_getline(&line, &n, stdin);
		if (size == -1)
			break ;
		if (!ft_strncmp(line, delimiter, delimiter_len)
			&& line[delimiter_len] == '\n')
			break ;
		pos = ft_vector_size(res);
		if (ft_vector_resize(res, pos + size))
			return (1);
		ft_strcpy(&((char *)ft_vector_data(res))[pos], line);
	}
	free(line);
	return (0);
}

char	*here_doc(const char *delimiter, const char *prompt)
{
	int			fd;
	t_istream	stdin;
	t_vector	res;
	int			tmp;

	fd = STDIN_FILENO;
	if (ft_istream_init(&stdin, ft__read_fd, &fd))
		return (NULL);
	ft_vector_init(&res, sizeof(char));
	tmp = _internal(delimiter, prompt, &res, &stdin);
	ft_istream_destroy(&stdin);
	if (tmp)
	{
		ft_vector_destroy(&res);
		return (NULL);
	}
	return (ft_vector_data(&res));
}
