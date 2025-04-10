/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_exucution.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 15:14:21 by manter            #+#    #+#             */
/*   Updated: 2025/04/10 09:10:29 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_execute_pipex_in(int *fd, t_pipex pipex)
{
	int		in_fd;
	char	*clean_path;

	close(fd[0]);
	in_fd = open(pipex.input_file, O_RDONLY);
	if (in_fd == -1)
		(perror("Error opening input file"), ft_free(pipex, 1, fd));
	if (!pipex.first_cmd[0])
		(perror("Error in the command"), ft_free(pipex, 1, fd), close(in_fd));
	clean_path = ft_path_check(pipex.first_cmd[0], pipex.env_path);
	if (!clean_path)
		(perror("Error opening in path treatement"), \
		close(in_fd), ft_free(pipex, 1, fd));
	if (dup2(in_fd, STDIN_FILENO) == -1 || dup2(fd[1], STDOUT_FILENO) == -1)
		(perror("Error redirecting input/output"), close(in_fd), \
		free(clean_path), ft_free(pipex, 1, fd));
	(close(in_fd), close(fd[1]));
	execve(clean_path, pipex.first_cmd, pipex.env_vars);
	perror("Exec failed for");
	free(clean_path);
	ft_free(pipex, -1, fd);
}

void	ft_execute_pipex_out(int *fd, t_pipex pipex)
{
	int		out_fd;
	char	*clean_path;

	close(fd[1]);
	out_fd = open(pipex.output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (out_fd == -1)
		(perror("Error opening input file"), ft_free(pipex, 2, fd));
	if (!pipex.second_cmd[0])
		(perror("Error in the command"), ft_free(pipex, 1, fd), close(out_fd));
	clean_path = ft_path_check(pipex.second_cmd[0], pipex.env_path);
	if (!clean_path)
		(perror("Error opening in path treatement"), \
		close(out_fd), ft_free(pipex, 2, fd));
	if (dup2(fd[0], STDIN_FILENO) == -1 || dup2(out_fd, STDOUT_FILENO) == -1)
		(perror("Error redirecting input/output"), \
		close(out_fd), free(clean_path), ft_free(pipex, 2, fd));
	close(fd[0]);
	close(out_fd);
	execve(clean_path, pipex.second_cmd, pipex.env_vars);
	perror("Exec failed for");
	free(clean_path);
	ft_free(pipex, -1, fd);
}
