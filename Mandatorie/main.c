/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 18:03:10 by manter            #+#    #+#             */
/*   Updated: 2025/04/09 22:42:03 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"
void ll()
{
	system("leaks pipex");
	
}
int main(int ac, char **av, char **env)
{
	t_pipex pipex;
	// atexit(ll);
	parsing_and_init(ac, av, env, &pipex);
	ft_pipex(pipex);
	return(0);
}