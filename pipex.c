/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brimarti <brimarti@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 16:13:24 by brimarti          #+#    #+#             */
/*   Updated: 2026/05/26 by brimarti                 ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	child_process(int *fd, t_data *data)
{
	int	filein;

	filein = open(data->infile, O_RDONLY);
	if (filein == -1)
	{
		perror(data->infile);
		close(fd[0]);
		close(fd[1]);
		ft_free(data);
		exit(EXIT_FAILURE);
	}
	dup2(filein, STDIN_FILENO);
	dup2(fd[1], STDOUT_FILENO);
	close(filein);
	close(fd[0]);
	close(fd[1]);
	execve(data->path1, data->cmd1, data->envp);
	perror(data->cmd1[0]);
	ft_free(data);
	exit(EXIT_FAILURE);
}

static void	parent_process(int *fd, t_data *data)
{
	int	fileout;

	fileout = open(data->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fileout == -1)
	{
		perror(data->outfile);
		close(fd[0]);
		close(fd[1]);
		ft_free(data);
		exit(EXIT_FAILURE);
	}
	dup2(fd[0], STDIN_FILENO);
	dup2(fileout, STDOUT_FILENO);
	close(fileout);
	close(fd[0]);
	close(fd[1]);
	execve(data->path2, data->cmd2, data->envp);
	perror(data->cmd2[0]);
	ft_free(data);
	exit(EXIT_FAILURE);
}

static void	init_pipex(char *argv[], char *envp[], t_data *data)
{
	ft_bzero(data, sizeof(t_data));
	data->envp = envp;
	data->infile = argv[1];
	data->cmd1 = ft_split(argv[2], ' ');
	data->cmd2 = ft_split(argv[3], ' ');
	data->outfile = argv[4];
	data->env_paths = paths_finder(envp);
	if (!data->cmd1 || !data->cmd2 || !data->cmd1[0] || !data->cmd2[0])
	{
		ft_putstr_fd("pipex: invalid command\n", 2);
		ft_free(data);
		exit(EXIT_FAILURE);
	}
	data->path1 = command_finder(data->cmd1[0], data->env_paths);
	data->path2 = command_finder(data->cmd2[0], data->env_paths);
	if (!data->path1 || !data->path2)
	{
		ft_putstr_fd("pipex: command not found\n", 2);
		ft_free(data);
		exit(127);
	}
}

static int	run_pipex(t_data *data)
{
	int		fd[2];
	pid_t	pid1;
	pid_t	pid2;
	int		status;

	if (pipe(fd) == -1)
		return (perror("pipe"), ft_free(data), 1);
	pid1 = fork();
	if (pid1 == -1)
		return (perror("fork"), ft_free(data), 1);
	if (pid1 == 0)
		child_process(fd, data);
	pid2 = fork();
	if (pid2 == -1)
		return (perror("fork"), ft_free(data), 1);
	if (pid2 == 0)
		parent_process(fd, data);
	close(fd[0]);
	close(fd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, &status, 0);
	ft_free(data);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

int	main(int argc, char *argv[], char *envp[])
{
	t_data	data;

	if (argc != 5)
	{
		ft_putstr_fd("Usage: ./pipex infile \"cmd1\" \"cmd2\" outfile\n", 2);
		return (1);
	}
	init_pipex(argv, envp, &data);
	return (run_pipex(&data));
}
