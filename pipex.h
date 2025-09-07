/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 06:38:18 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/08 06:38:36 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stddef.h>

typedef struct s_var
{
	const char	**cmds;
	size_t		size;
	const char	*infile;
	const char	*outfile;
	int			here_doc;
	int			append;
}				t_var;

int				pipex(const t_var *var);

#endif
