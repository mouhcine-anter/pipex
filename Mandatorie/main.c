/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 18:03:10 by manter            #+#    #+#             */
/*   Updated: 2025/04/10 00:17:05 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	leaks_check(void)
{
	system("leaks pipex");
	system("lsof -c pipex");
}

int	main(int ac, char **av, char **env)
{
	t_pipex	pipex;

	atexit(leaks_check);
	// printf("PID: %d\n", getpid());
	// sleep(10);
	parsing_and_init(ac, av, env, &pipex);
	ft_pipex(pipex);
	return (0);
}
