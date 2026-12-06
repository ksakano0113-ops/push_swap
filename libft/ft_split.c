/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skenaki <skenaki@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 01:21:55 by skenaki           #+#    #+#             */
/*   Updated: 2026/10/14 21:09:58 by skenaki          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(char const *s, char c)
{
	size_t	count;

	count = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s)
			count++;
		while (*s && *s != c)
			s++;
	}
	return (count);
}

static void	free_all(char **arr, size_t n)
{
	while (n > 0)
	{
		n--;
		free(arr[n]);
	}
	free(arr);
}

static size_t	word_len(char const *s, char c)
{
	char	*end;

	end = ft_strchr(s, c);
	if (end == NULL)
		return (ft_strlen(s));
	return ((size_t)(end - s));
}

static int	fill_words(char **arr, char const *s, char c)
{
	size_t	i;
	size_t	len;

	i = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s == '\0')
			break ;
		len = word_len(s, c);
		arr[i] = ft_substr(s, 0, len);
		if (arr[i] == NULL)
		{
			free_all(arr, i);
			return (0);
		}
		i++;
		s += len;
	}
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**arr;

	if (s == NULL)
		return (NULL);
	arr = ft_calloc(count_words(s, c) + 1, sizeof(char *));
	if (arr == NULL)
		return (NULL);
	if (!fill_words(arr, s, c))
		return (NULL);
	return (arr);
}
