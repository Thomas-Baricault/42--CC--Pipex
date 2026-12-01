/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:30:13 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:30:14 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

# include "libft/libft.h"

void	command_not_found_error(char *cmd);
void	execution_error(const char *prefix, int need_exit);
void	piped_execution_error(const char *prefix, int *pipe_fd);
void	usage_error(void);
void	usage_simple_error(void);

void	open_heredoc(const char *limiter);
void	open_infile(const char *path);
void	open_outfile(const char *path, int flag);

void	execute(const char *cmd, char **env);
void	run(const char *cmd, char **env);

#endif