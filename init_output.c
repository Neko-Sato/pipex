/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_output.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hshimizu <hshimizu@42tokyo.student.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 22:36:26 by hshimizu          #+#    #+#             */
/*   Updated: 2025/10/10 03:02:02 by hshimizu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	init_output(t_var *var, int argc, char **argv, char **envp)
{
	(void)envp;
	if (var->double_angle_brackets)
		var->output.type = OUT_APPEND;
	else
		var->output.type = OUT_OVERWRITE;
	var->output.value.filename = argv[argc - 1];
	return (0);
}

void	deinit_output(t_var *var)
{
	(void)var;
}
