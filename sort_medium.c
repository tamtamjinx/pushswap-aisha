/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abaninas <abaninas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 14:45:21 by abaninas          #+#    #+#             */
/*   Updated: 2026/11/23 13:03:44 by abaninas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    set_index(t_stack *stack)
{
	t_stack *current;
	t_stack *temp;
	int index;

	current = stack;
	while (current)
	{
		index = 0;
		temp = stack;
		while (temp)
		{
			if (temp->value < current->value)
				index++;
			temp = temp->next;
		}
		current->index = index;
		current = current->next;
	}
}

int get_chunk_size(int size)
{
	int i;

	i = 1;
	while (i * i < size)
	i++;
	return (i);
}
int get_stack_size(t_stack *stack)
{
	int	count;
	
	count = 0;
	while (stack)
	{
		count++;
		stack = stack->next;
	}
	return (count);
}


void    push_chunks(t_stack **a, t_stack **b)
{
    int chunk_size;
    int pushed;

    chunk_size = get_chunk_size(get_stack_size(*a));
    pushed = 0;
    while (*a)
    {
        if ((*a)->index <= pushed)
        {
            pb(a, b);
            rb(b);
            pushed++;
        }
        else if ((*a)->index <= pushed + chunk_size)
        {
            pb(a, b);
            pushed++;
        }
        else
            ra(a);
    }
}
static int find_max_position(t_stack *stack)
{
    int max;
    int pos;
    int max_pos;

    max = -1;
    pos = 0;
    max_pos = 0;
    while (stack)
    {
        if (stack->index > max)
        {
            max = stack->index;
            max_pos = pos;
        }
        pos++;
        stack = stack->next;
    }
    return (max_pos);
}

static void push_back_to_a(t_stack **a, t_stack **b)
{
    int size;
    int max_pos;

    while (*b)
    {
        size = get_stack_size(*b);
        max_pos = find_max_position(*b);
        if (max_pos <= size / 2)
        {
            while (max_pos > 0)
            {
                rb(b);
                max_pos--;
            }
        }
        else
        {
            while (max_pos < size)
            {
                rrb(b);
                max_pos++;
            }
        }
        pa(a, b);
    }
}

void    sort_medium(t_stack **a, t_stack **b)
{
    if (!a || !*a || !b)
        return ;
    set_index(*a);
    push_chunks(a, b);
    push_back_to_a(a, b);
}