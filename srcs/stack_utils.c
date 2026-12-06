/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kenagano <kenagano@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 22:24:13 by kenagano          #+#    #+#             */
/*   Updated: 2026/12/06 22:24:16 by kenagano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

t_node	*new_node(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (node == NULL)
		return (NULL);
	node->value = value;
	node->index = -1;
	node->next = NULL;
	return (node);
}

void	add_bottom(t_node **top, t_node *node)
{
	t_node	*last;

	if (*top == NULL)
	{
		*top = node;
		return ;
	}
	last = *top;
	while (last->next != NULL)
		last = last->next;
	last->next = node;
}

void	print_stacks(t_stacks *s)
{
	t_node	*now;

	printf("a:");
	now = s->a;
	while (now != NULL)
	{
		printf(" %d", now->value);
		now = now->next;
	}
	printf("\nb:");
	now = s->b;
	while (now != NULL)
	{
		printf(" %d", now->value);
		now = now->next;
	}
	printf("\n");
}
