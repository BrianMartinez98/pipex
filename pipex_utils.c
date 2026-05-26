/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brimarti <brimarti@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 16:13:38 by brimarti          #+#    #+#             */
/*   Updated: 2026/05/26 by brimarti                 ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

char	**paths_finder(char *envp[])
{
	int	i;

	i = 0;
	while (envp && envp[i])
	{
		if (!ft_strncmp(envp[i], "PATH=", 5))
			return (ft_split(envp[i] + 5, ':'));
		i++;
	}
	return (NULL);
}

static char	*build_command_path(char *command, char *path)
{
	char	*directory;
	char	*full_path;

	directory = ft_strjoin(path, "/");
	if (!directory)
		return (NULL);
	full_path = ft_strjoin(directory, command);
	free(directory);
	return (full_path);
}

char	*command_finder(char *command, char **paths)
{
	int		i;
	char	*full_path;

	if (!command || !*command)
		return (NULL);
	if (ft_strchr(command, '/'))
	{
		if (access(command, X_OK) == 0)
			return (ft_strdup(command));
		return (NULL);
	}
	i = 0;
	while (paths && paths[i])
	{
		full_path = build_command_path(command, paths[i]);
		if (!full_path)
			return (NULL);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		free(full_path);
		i++;
	}
	return (NULL);
}

void	ft_free(t_data *data)
{
	if (!data)
		return ;
	free_array(data->env_paths);
	free_array(data->cmd1);
	free_array(data->cmd2);
	free(data->path1);
	free(data->path2);
}
