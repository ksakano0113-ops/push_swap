/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skenaki <skenaki@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 02:20:55 by skenaki           #+#    #+#             */
/*   Updated: 2026/10/14 21:10:12 by skenaki          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stddef.h>
#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*dst;
	size_t	slen;

	if (s == NULL)
		return (NULL);
	slen = ft_strlen(s);
	if (start >= slen)
		return (ft_strdup(""));
	if (len >= slen - start)
		len = slen - start;
	dst = ft_calloc(len + 1, sizeof(char));
	if (dst == NULL)
		return (NULL);
	ft_memcpy(dst, s + start, len);
	return (dst);
}

// /* test: cc -Wall -Wextra -Werror ft_substr.c ft_strlen.c && ./a.out */
// int	main(void)
// {
// 	char	*s;

// 	s = ft_substr("Hello, World", 7, 5);
// 	printf("%s\n", s);
// 	free(s);
// 	return (0);
// }
