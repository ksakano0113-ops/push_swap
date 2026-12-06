/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skenaki <skenaki@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 01:55:22 by skenaki           #+#    #+#             */
/*   Updated: 2026/12/07 01:55:23 by skenaki          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include "libft.h"

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
}	t_node;

typedef struct s_stacks
{
	t_node	*a;
	t_node	*b;
	int		size_a;
	int		size_b;
}	t_stacks;

/* stack_utils.c */
t_node	*new_node(int value);
void	add_bottom(t_node **top, t_node *node);
void	print_stacks(t_stacks *s);

/* op_swap.c / op_push.c */
void	swap(t_node **top);
void	push(t_node **from, t_node **to);

/* parse.c */
void	parse_args(t_stacks *s, int argc, char **argv);

/* free_utils.c */
void	free_split(char **words);
void	free_stack(t_node **top);
void	error_exit(t_stacks *s);

#endif
