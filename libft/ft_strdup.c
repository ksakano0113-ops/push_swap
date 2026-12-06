/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skenaki <skenaki@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 13:15:45 by skenaki           #+#    #+#             */
/*   Updated: 2026/10/11 17:34:13 by skenaki          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>
#include "libft.h"

char	*ft_strdup(const char *s1)
{
	char	*dest;

	dest = ft_calloc(ft_strlen(s1) + 1, 1);
	if (dest == NULL)
		return (NULL);
	else
		ft_strlcpy(dest, s1, ft_strlen(s1) + 1);
	return (dest);
}
