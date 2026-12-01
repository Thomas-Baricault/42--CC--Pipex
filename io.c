/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   io.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:29:52 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:29:53 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	use_fd(int new, int old)
{
	dup2(new, old);
	close(new);
	return ;
}

void	open_heredoc(const char *limiter)
{
	int		pipe_fd[2];
	char	*line;
	size_t	len;

	if (pipe(pipe_fd) == -1)
		execution_error("pipe", 1);
	len = ft_strlen(limiter);
	while (1)
	{
		ft_putstr_fd("> ", 1);
		line = get_next_line(STDIN_FILENO);
		if (line == NULL)
			piped_execution_error("heredoc", pipe_fd);
		if (ft_strlen(line) == len + 1 && ft_strncmp(line, limiter, len) == 0)
		{
			free(line);
			break ;
		}
		ft_putstr_fd(line, pipe_fd[1]);
		free(line);
	}
	close(pipe_fd[1]);
	use_fd(pipe_fd[0], STDIN_FILENO);
	return ;
}

void	open_infile(const char *path)
{
	if (access(path, R_OK) == -1)
		execution_error(path, 0);
	use_fd(open(path, O_RDONLY), STDIN_FILENO);
	return ;
}

void	open_outfile(const char *path, int flag)
{
	use_fd(open(path, O_CREAT | O_WRONLY | flag, 0644), STDOUT_FILENO);
	return ;
}
