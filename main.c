/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:29:55 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:29:56 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **env)
{
	int	heredoc;
	int	i;

	heredoc = argc > 1 && ft_strcmp(argv[1], "here_doc") == 0;
	if (argc < 5 + heredoc)
		usage_error();
	if (access(argv[argc - 1], F_OK) == 0 && access(argv[argc - 1], W_OK) == -1)
		execution_error(argv[argc - 1], 1);
	if (heredoc)
		open_heredoc(argv[2]);
	else
		open_infile(argv[1]);
	i = 2 + heredoc;
	while (i < argc - 2)
		run(argv[i++], env);
	if (heredoc)
		open_outfile(argv[argc - 1], O_APPEND);
	else
		open_outfile(argv[argc - 1], O_TRUNC);
	execute(argv[i], env);
	return (EXIT_SUCCESS);
}
