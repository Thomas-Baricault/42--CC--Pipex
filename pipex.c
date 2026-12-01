/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:30:09 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:30:11 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **env)
{
	int	i;

	if (argc != 5)
		usage_simple_error();
	if (access(argv[argc - 1], F_OK) == 0 && access(argv[argc - 1], W_OK) == -1)
		execution_error(argv[argc - 1], 1);
	open_infile(argv[1]);
	i = 2;
	while (i < argc - 2)
		run(argv[i++], env);
	open_outfile(argv[argc - 1], O_TRUNC);
	execute(argv[i], env);
	return (EXIT_SUCCESS);
}
