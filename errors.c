/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:29:27 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:29:47 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	command_not_found_error(char *cmd)
{
	ft_putstr_fd("pipex: command not found: ", 2);
	ft_putendl_fd(cmd, 2);
	free(cmd);
	exit(EXIT_FAILURE);
	return ;
}

void	execution_error(const char *prefix, int need_exit)
{
	ft_putstr_fd("pipex: ", 2);
	ft_putstr_fd(prefix, 2);
	ft_putstr_fd(": ", 2);
	ft_putendl_fd(strerror(errno), 2);
	if (need_exit)
		exit(EXIT_SUCCESS);
	return ;
}

void	piped_execution_error(const char *prefix, int *pipe_fd)
{
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	execution_error(prefix, 1);
	return ;
}

void	usage_error(void)
{
	ft_putendl_fd("Usage:", 2);
	ft_putendl_fd("  ./pipex <infile> <cmd0> <cmd1> ... <cmdn> <outfile>", 2);
	ft_putendl_fd(
		"  ./pipex here_doc <limiter> <cmd0> <cmd1> ... <cmdn> <outfile>", 2);
	exit(EXIT_SUCCESS);
	return ;
}

void	usage_simple_error(void)
{
	ft_putendl_fd("Usage:", 2);
	ft_putendl_fd("  ./pipex <infile> <cmd0> <cmd1> <outfile>", 2);
	exit(EXIT_SUCCESS);
	return ;
}
