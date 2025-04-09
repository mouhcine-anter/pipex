/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 10:20:58 by manter            #+#    #+#             */
/*   Updated: 2025/04/10 00:15:48 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_free_array(char **data)
{
	int	i;

	if (!data)
		return ;
	i = 0;
	while (data[i])
	{
		free(data[i]);
		data[i] = NULL;
		i++;
	}
	free(data);
	data = NULL;
}

void	ft_free(t_pipex pipex, int flage1, int fd[2])
{
	ft_free_array(pipex.env_path);
	pipex.env_path = NULL;
	ft_free_array(pipex.first_cmd);
	pipex.first_cmd = NULL;
	ft_free_array(pipex.second_cmd);
	pipex.second_cmd = NULL;
	if (flage1 == 0)
	{
		close(fd[0]);
		close(fd[1]);
	}
	else if (flage1 == 1)
		close(fd[1]);
	else if (flage1 == 2)
		close(fd[0]);
	exit(0);
}

void	ft_pipex(t_pipex pipex)
{
	int	fd[2];
	int	f_id;
	int	s_id;
	int	flag;

	flag = pipe(fd);
	if (flag == -1)
		(perror("Pipe failed"), ft_free(pipex, flag, fd));
	f_id = fork();
	if (f_id == -1)
		(perror("Fork failed"), ft_free(pipex, 0, fd));
	if (f_id == 0)
		ft_execute_pipex_in(fd, pipex);
	s_id = fork();
	if (s_id == -1)
		(perror("Fork failed"), waitpid(f_id, NULL, 0), ft_free(pipex, 0, fd));
	if (s_id == 0)
		ft_execute_pipex_out(fd, pipex);
	close(fd[0]);
	close(fd[1]);
	waitpid(f_id, NULL, 0);
	waitpid(s_id, NULL, 0);
	ft_free(pipex, -1, fd);
}
