/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 03:44:12 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/14 02:32:53 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char *argv[], char *envp[])
{
	int		tmp;
	t_var	var;
	int		status;

	status = init(&var, argc, argv, envp);
	if (!status)
		tmp = pipex(&(t_pipex){
				ft_vector_data(&var.cmds),
				ft_vector_size(&var.cmds),
				&var.input,
				&var.output,
				(char *const *)envp,
			});
	else
		tmp = 1;
	deinit(&var, status);
	return (tmp);
}
