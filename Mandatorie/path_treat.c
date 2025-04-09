/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_treat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 13:08:03 by manter            #+#    #+#             */
/*   Updated: 2025/04/10 00:08:31 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len] != '\0')
		len++;
	return (len);
}

static char	*ft_full_join(const char *s1, const char *s2)
{
	char	*temp;
	char	*result;

	temp = ft_strjoin(s1, "/");
	result = ft_strjoin(temp, s2);
	free(temp);
	return (result);
}

char	*ft_path_check(char *command, char **env_path)
{
	int		i;
	char	*final_path;

	i = 0;
	while (command[i])
	{
		if (command[i] == '/')
			if (access(command, X_OK) == 0)
				return (ft_strdup(command));
		i++;
	}
	i = 0;
	while (env_path[i])
	{
		final_path = ft_full_join(env_path[i], command);
		if (!final_path)
			return (NULL);
		if (access(final_path, X_OK) == 0)
			return (final_path);
		free(final_path);
		i++;
	}
	return (NULL);
}
