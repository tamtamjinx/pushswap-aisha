/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abaninas <abaninas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 14:45:00 by abaninas          #+#    #+#             */
/*   Updated: 2026/11/23 13:05:34 by abaninas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include "libft/libft.h"
typedef struct s_stack
{
	int             value;
	int 			index;
	struct s_stack  *next;
}   t_stack;

double	compute_disorder(t_stack *a);
void	sort_medium(t_stack **a, t_stack **b);
void	sort_adaptive(t_stack **a, t_stack **b);
int	get_stack_size(t_stack *stack);
void	set_index(t_stack *stack);
int		parse_args(int argc, char **argv, int first_arg, t_stack **a);
int		parse_number(const char *str, int *number);
int		has_duplicate(t_stack *stack, int number);
t_stack	*create_node(int value);
void	stack_add_back(t_stack **stack, t_stack **last,
			t_stack *new_node);
void	free_stack(t_stack **stack);
void	free_split(char **tokens);
int	get_chunk_size(int size);
int	push_swap(int argc, char **argv, t_stack **a, t_stack **b);
void	push_chunks(t_stack **a, t_stack **b);
void	sort_simple(t_stack **a, t_stack **b);
void	sort_medium(t_stack **a, t_stack **b);
void	sort_complex(t_stack **a, t_stack **b);
void	assign_indices(t_stack *a);
void	sort_adaptive(t_stack **a, t_stack **b);
void	sa(t_stack **a);
void	sb(t_stack **b);
void	ss(t_stack **a, t_stack **b);
void	pa(t_stack **a, t_stack **b);
void	pb(t_stack **a, t_stack **b);
void	ra(t_stack **a);
void	rb(t_stack **b);
void	rr(t_stack **a, t_stack **b);
void	rra(t_stack **a);
void	rrb(t_stack **b);
void	rrr(t_stack **a, t_stack **b);
#endif
