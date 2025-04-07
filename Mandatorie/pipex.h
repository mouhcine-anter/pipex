/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/05 18:09:34 by manter            #+#    #+#             */
/*   Updated: 2025/04/07 15:33:59 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
typedef struct s_pipex
{
	char			**env_path;
	char			**env_vars;
	char			**cmd_args;
	char			**first_cmd;
	char			**second_cmd;
	int				cmd_arg_count;
	const char		*input_file;
	const char		*output_file;
}	t_pipex;

void parsing_and_init(int ac, char **av, char **env, t_pipex *pipex);
char	*ft_strstr(const char *haystack, const char *needle);
char	*ft_strchr(const char *s, int c);
char	**ft_split(char const *s, char c);
size_t	ft_strlen(const char *str);