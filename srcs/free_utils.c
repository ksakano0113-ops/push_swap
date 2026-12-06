/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skenaki <skenaki@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 01:55:29 by skenaki           #+#    #+#             */
/*   Updated: 2026/12/07 01:55:30 by skenaki          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_split(char **words)
{
	int	i;

	if (words == NULL)
		return ;
	i = 0;
	while (words[i] != NULL)
	{
		free(words[i]);
		i++;
	}
	free(words);
}

void	free_stack(t_node **top)
{
	t_node	*next;

	while (*top != NULL)
	{
		next = (*top)->next;
		free(*top);
		*top = next;
	}
}

/* 全部 free してから Error を出して終了 */
void	error_exit(t_stacks *s)
{
	free_stack(&s->a);
	free_stack(&s->b);
	write(2, "Error\n", 6);
	exit(1);
}
