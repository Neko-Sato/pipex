/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_quotes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 20:07:01 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/14 02:54:48 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <libft.h>
#include <stdlib.h>

static inline int	_parser_loop(char **s, char **pos, int *in_quote)
{
	if (!**s)
		return (1);
	if (!*in_quote && (**s == '"' || **s == '\''))
		*in_quote = *(*s)++;
	else if (*in_quote && **s == *in_quote)
		*in_quote = ((*s)++, 0);
	else if (**s == '\\' && *in_quote != '\'')
	{
		if (!*(++(*s)))
			return (-1);
		*(*pos)++ = *(*s)++;
	}
	else if (!*in_quote && ft_isspace(**s))
		return ((*s)++, 1);
	else
		*(*pos)++ = *(*s)++;
	return (0);
}

static char	*_parser(char *s, char **save, int *error)
{
	int		tmp;
	char	*start;
	char	*pos;
	int		in_quote;

	if (!s)
		s = *save;
	s = ft_skip_whitespace(s);
	if (!*s)
		return (NULL);
	tmp = 0;
	start = s;
	in_quote = 0;
	pos = s;
	while (!tmp)
		tmp = _parser_loop(&s, &pos, &in_quote);
	if (tmp == -1 || in_quote)
	{
		*error = 1;
		return (NULL);
	}
	*pos = '\0';
	*save = s;
	return (start);
}

static inline int	_internal(t_vector *res, const char *s, int *error)
{
	char	*copy;
	char	*save;
	char	*tmp;

	copy = ft_strdup(s);
	if (!copy)
		return (1);
	tmp = _parser(copy, &save, error);
	while (1)
	{
		if (*error)
			return (free(copy), 1);
		if (!tmp)
			break ;
		tmp = ft_strdup(tmp);
		if (!tmp || ft_vector_resize(res, ft_vector_size(res) + 1))
			return (free(tmp), free(copy), 1);
		((char **)ft_vector_data(res))[ft_vector_size(res) - 1] = tmp;
		tmp = _parser(NULL, &save, error);
	}
	return (free(copy), 0);
}

static inline void	_release(t_vector *res)
{
	char	**data;
	size_t	i;

	data = ft_vector_data(res);
	i = ft_vector_size(res);
	while (i)
		free(data[--i]);
	ft_vector_resize(res, 0);
}

char	**split_quotes(const char *s, int *error)
{
	t_vector	tmp;
	char		**result;

	ft_vector_init(&tmp, sizeof(char *), NULL);
	if (_internal(&tmp, s, error))
		return (_release(&tmp), NULL);
	result = malloc(sizeof(char *) * (ft_vector_size(&tmp) + 1));
	if (!result)
		return (_release(&tmp), NULL);
	ft_memcpy(result, ft_vector_data(&tmp),
		sizeof(char *) * ft_vector_size(&tmp));
	result[ft_vector_size(&tmp)] = NULL;
	return (result);
}



