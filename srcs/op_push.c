/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op_push.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kenagano <kenagano@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 22:24:33 by kenagano          #+#    #+#             */
/*   Updated: 2026/12/06 22:24:35 by kenagano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push(t_node **from, t_node **to)
{
	t_node	*moving;

	if (*from == NULL)
		return ;
	moving = *from;
	*from = moving->next;
	moving->next = *to;
	*to = moving;
}
