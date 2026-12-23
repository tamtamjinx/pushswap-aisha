/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abaninas <abaninas@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 14:45:08 by abaninas          #+#    #+#             */
/*   Updated: 2026/11/23 12:56:59 by abaninas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_stack *a)
{
	t_stack	*current;
	t_stack	*temp;
	int		total;
	int		inversions;

	total = 0;
	inversions = 0;
	current = a;
	while (current)
	{
		temp = current->next;
		while (temp)
		{
			total++;
			if (current->value > temp->value)
				inversions++;
			temp = temp->next;
		}
		current = current->next;
	}
	if (total == 0)
		return (0);
	return ((double)inversions / total);
}