/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 03:44:12 by hshimizu          #+#    #+#             */
/*   Updated: 2025/09/08 06:52:08 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
#include <ft_printf.h>
#include <libft.h>

static inline int	_var_init(t_var *var, int argc, char *args[], int here_doc)
{
	if (argc < 4)
		return (-1);
	var->infile = args[0];
	var->cmds = (const char **)&args[1];
	var->size = argc - 2;
	var->outfile = args[argc - 1];
	var->here_doc = here_doc;
	var->append = here_doc;
	return (0);
}

int	main(int argc, char *argv[])
{
	int		here_doc;
	t_var	var;

	here_doc = (1 < argc) && !ft_strcmp(argv[1], "here_doc");
	if (_var_init(&var, argc - 1 - here_doc, &argv[1 + here_doc], here_doc))
	{
		ft_dprintf(2, "Usage: %s infile cmd1 ... cmdN outfile\n", argv[0]);
		ft_dprintf(2, "Usage: %s here_doc limter cmd1 ... cmdN outfile\n",
			argv[0]);
		return (1);
	}
	return (pipex(&var));
}
