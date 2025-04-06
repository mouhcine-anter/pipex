/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 18:10:24 by manter            #+#    #+#             */
/*   Updated: 2025/04/06 23:22:07 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "pipex.h"

char *ft_find_path(char **env)
{
	int i;
	char *path;
	i = 0;
	while(env[i])
	{
		if(ft_strnstr(env[i], "PATH="))
		{
			path = ft_strchr(env[i], '/');
			if(path)
				return (path);
		}
		i++;
	}
}

void ft_init(char **av, char **env, t_pipex *pipex)
{

	char **path;

	path = ft_split(ft_find_path(env), ':');
	if(!path)
		write(2,"something went wrong with your env\n",35);
	
}

void parsing_and_init(int ac, char **av, char **env, t_pipex *pipex)
{
	if (ac != 5)
		write(2, "wrong input : $> < file1 cmd1 | cmd2 > file2 \n",46);
	if(!env)
		write(2,"no env found\n",12);
	ft_init(av, env, pipex);

}