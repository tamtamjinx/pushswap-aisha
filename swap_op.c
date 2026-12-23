#include "push_swap.h"

static int	swap_stack(t_stack **stack)
{
	int	temp;

	if (!stack || !*stack || !(*stack)->next)
		return (0);
	temp = (*stack)->value;
	(*stack)->value = (*stack)->next->value;
	(*stack)->next->value = temp;
	temp = (*stack)->index;
	(*stack)->index = (*stack)->next->index;
	(*stack)->next->index = temp;
	return (1);
}

void	sa(t_stack **a)
{
	if (swap_stack(a))
		write(1, "sa\n", 3);
}

void	sb(t_stack **b)
{
	if (swap_stack(b))
		write(1, "sb\n", 3);
}

void	ss(t_stack **a, t_stack **b)
{
	int	changed;

	changed = 0;
	if (swap_stack(a))
		changed = 1;
	if (swap_stack(b))
		changed = 1;
	if (changed)
		write(1, "ss\n", 3);
}
