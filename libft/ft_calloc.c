/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skenaki <skenaki@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 12:40:04 by skenaki           #+#    #+#             */
/*   Updated: 2026/10/09 15:28:18 by skenaki          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "libft.h"

void	*ft_calloc(size_t count, size_t size)
{
	char	*dest;

	if (size != 0 && count > (SIZE_MAX / size))
		return (NULL);
	dest = (char *)malloc(count * size);
	if (dest == NULL)
	{
		return (NULL);
	}
	ft_bzero(dest, count * size);
	return (dest);
}
