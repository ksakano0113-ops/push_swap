/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skenaki <skenaki@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 01:55:44 by skenaki           #+#    #+#             */
/*   Updated: 2026/12/07 01:55:45 by skenaki          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* OK: "+12" "-5" "007"   NG: "" "+" "1a" "--1" */
static int	is_number(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

/* int の範囲外なら 0 を返す */
static int	to_int(char *str, int *out)
{
	long	num;
	int		sign;
	int		i;

	num = 0;
	sign = 1;
	i = 0;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] != '\0')
	{
		num = num * 10 + (str[i] - '0');
		if (sign * num > INT_MAX || sign * num < INT_MIN)
			return (0);
		i++;
	}
	*out = (int)(sign * num);
	return (1);
}

static int	has_duplicate(t_node *top, int value)
{
	while (top != NULL)
	{
		if (top->value == value)
			return (1);
		top = top->next;
	}
	return (0);
}

/* 数字1つをチェックしてAの下に積む */
static int	add_number(t_stacks *s, char *word)
{
	int		value;
	t_node	*node;

	if (!is_number(word) || !to_int(word, &value))
		return (0);
	if (has_duplicate(s->a, value))
		return (0);
	node = new_node(value);
	if (node == NULL)
		return (0);
	add_bottom(&s->a, node);
	s->size_a++;
	return (1);
}

/* 対応: ./push_swap 3 2 1 と "3 2 1" */
void	parse_args(t_stacks *s, int argc, char **argv)
{
	char	**words;
	int		i;
	int		j;

	i = 1;
	while (i < argc)
	{
		words = ft_split(argv[i], ' ');
		if (words == NULL || words[0] == NULL)
		{
			free_split(words);
			error_exit(s);
		}
		j = 0;
		while (words[j] != NULL)
		{
			if (!add_number(s, words[j++]))
			{
				free_split(words);
				error_exit(s);
			}
		}
		free_split(words);
		i++;
	}
}
