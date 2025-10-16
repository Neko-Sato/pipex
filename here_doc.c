/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 23:45:56 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/16 18:11:56 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <errno.h>
#include <fcntl.h>
#include <ft_printf.h>
#include <libft.h>
#include <unistd.h>

int	here_doc(t_vector *result, t_istream *is, const char *delimiter,
	const char *prompt)
{
	const size_t	delimiter_len = ft_strlen(delimiter);
	char			*line;
	size_t			n;
	ssize_t			size;
	size_t			pos;

	ft_vector_resize(result, 0);
	line = NULL;
	n = 0;
	while (1)
	{
		if (prompt)
			ft_dprintf(STDERR_FILENO, "%s", prompt);
		size = ft_istream_getline(&line, &n, is);
		if (size == -1)
			break ;
		if (!ft_strncmp(line, delimiter, delimiter_len)
			&& line[delimiter_len] == '\n')
			break ;
		pos = ft_vector_size(result);
		if (ft_vector_resize(result, pos + size))
			return (free(line), 1);
		ft_memcpy(&((char *)ft_vector_data(result))[pos], line, size);
	}
	return (free(line), 0);
}
