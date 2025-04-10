/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 18:10:24 by manter            #+#    #+#             */
/*   Updated: 2025/04/10 10:44:01 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	ft_chek(char *str)
{
	int	len;

	if (!str)
		return (1);
	len = ft_strlen(str);
	if (((str[0] >= 9 && str[0] <= 13) || str[0] == ' ') \
	|| ((str[len - 1] >= 9 && str[len - 1] <= 13) \
	|| str[len - 1] == ' '))
		return (1);
	return (0);
}

static char	*ft_find_path(char **env)
{
	int		i;
	char	*path;

	i = 0;
	while (env[i])
	{
		if (ft_strstr(env[i], "PATH="))
		{
			path = ft_strchr(env[i], '/');
			if (path)
				return (path);
		}
		i++;
	}
	return (NULL);
}

static void	ft_init(char **av, char **env, t_pipex *pipex)
{
	char	**path;
	char	**cmd1;
	char	**cmd2;

	if (ft_chek(av[2]))
		(write(2, "command not found\n", 18));
	if (ft_chek(av[3]))
		(write(2, "command not found\n", 18), exit(1));
	path = ft_split(ft_find_path(env), ':');
	if (!path)
		(write(2, "something went wrong with your env\n", 35), exit(1));
	cmd1 = ft_split(av[2], ' ');
	if (!cmd1)
		(write(2, "something went wrong with your cmd\n", 35), \
		ft_free_array(path), exit(1));
	cmd2 = ft_split(av[3], ' ');
	if (!cmd2)
		(write(2, "something went wrong with your cmd\n", 35), \
		ft_free_array(cmd1), ft_free_array(path), exit(1));
	pipex->env_vars = env;
	pipex->env_path = path;
	pipex->first_cmd = cmd1;
	pipex->second_cmd = cmd2;
	pipex->input_file = av[1];
	pipex->output_file = av[4];
}

void	parsing_and_init(int ac, char **av, char **env, t_pipex *pipex)
{
	if (ac != 5)
	{
		write(2, "wrong input : $> < file1 cmd1 | cmd2 > file2 \n", 46);
		exit(1);
	}
	if (!env)
		(write(2, "no env found\n", 12), exit(1));
	ft_init(av, env, pipex);
}
