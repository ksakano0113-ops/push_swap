/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kenagano <kenagano@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 18:00:37 by kenagano          #+#    #+#             */
/*   Updated: 2026/12/06 22:01:59 by kenagano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_stacks	s;

	s.a = NULL;
	s.b = NULL;
	s.size_a = 0;
	s.size_b = 0;
	if (argc < 2)
		return (0);
	parse_args(&s, argc, argv);
	print_stacks(&s);
	free_stack(&s.a);
	free_stack(&s.b);
	return (0);
}
