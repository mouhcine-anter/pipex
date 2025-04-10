/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 18:09:34 by manter            #+#    #+#             */
/*   Updated: 2025/04/10 10:22:09 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>

typedef struct s_pipex
{
	char			**env_path;
	char			**env_vars;
	char			**first_cmd;
	char			**second_cmd;
	const char		*input_file;
	const char		*output_file;
}	t_pipex;

void	parsing_and_init(int ac, char **av, char **env, t_pipex *pipex);
char	*ft_strstr(const char *haystack, const char *needle);
char	*ft_strchr(const char *s, int c);
char	**ft_split(char const *s, char c);
size_t	ft_strlen(const char *str);
char	*ft_strdup(const char *s1);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_path_check(char *command, char **env_path);
void	ft_execute_pipex_out(int *fd, t_pipex pipex);
void	ft_execute_pipex_in(int *fd, t_pipex pipex);
void	ft_pipex(t_pipex pipex);
void	ft_free(t_pipex pipex, int flag, int fd[2]);
void	ft_free_array(char **data);

#endif
