/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:30:15 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:30:16 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	**ft_get_paths(char **env)
{
	while (*env)
	{
		if (ft_strlen(*env) >= 5 && ft_strncmp(*env, "PATH=", 5) == 0)
			return (ft_split(*env + 5, ':'));
		env++;
	}
	return (NULL);
}

static char	*find_exe(const char *cmd, char **env)
{
	char	**paths;
	char	**ptr;
	char	*path;
	char	*exe;

	paths = ft_get_paths(env);
	if (paths == NULL)
		return (NULL);
	ptr = paths;
	while (*ptr)
	{
		path = ft_strjoin(*ptr++, "/");
		if (path == NULL)
			return (ft_free_tab(paths), NULL);
		exe = ft_strjoin(path, cmd);
		free(path);
		if (exe == NULL)
			return (ft_free_tab(paths), NULL);
		if (access(exe, F_OK | X_OK) == 0)
			return (ft_free_tab(paths), exe);
		free(exe);
	}
	ft_free_tab(paths);
	return (ft_strdup(cmd));
}

void	execute(const char *cmd, char **env)
{
	char	**argv;
	char	*path;

	argv = ft_split(cmd, ' ');
	if (argv == NULL)
		execution_error("split args", 1);
	path = find_exe(argv[0], env);
	if (path == NULL)
	{
		ft_free_tab(argv);
		execution_error(argv[0], 1);
	}
	execve(path, argv, env);
	ft_free_tab(argv);
	command_not_found_error(path);
	return ;
}

void	run(const char *cmd, char **env)
{
	pid_t	pid;
	int		pipe_fd[2];

	if (pipe(pipe_fd) == -1)
		execution_error("pipe", 1);
	pid = fork();
	if (pid == -1)
		execution_error("fork", 1);
	if (pid == 0)
	{
		close(pipe_fd[0]);
		dup2(pipe_fd[1], STDOUT_FILENO);
		close(pipe_fd[1]);
		execute(cmd, env);
	}
	else
	{
		close(pipe_fd[1]);
		dup2(pipe_fd[0], STDIN_FILENO);
		close(pipe_fd[0]);
		wait(NULL);
	}
	return ;
}
