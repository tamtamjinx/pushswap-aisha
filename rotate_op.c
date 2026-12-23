#include "push_swap.h"

static int	rotate_stack(t_stack **stack)
{
	t_stack	*first;
	t_stack	*last;

	if (!stack || !*stack || !(*stack)->next)
		return (0);
	first = *stack;
	*stack = first->next;
	first->next = NULL;
	last = *stack;
	while (last->next)
		last = last->next;
	last->next = first;
	return (1);
}

static int	reverse_rotate_stack(t_stack **stack)
{
	t_stack	*last;
	t_stack	*prev;

	if (!stack || !*stack || !(*stack)->next)
		return (0);
	prev = NULL;
	last = *stack;
	while (last->next)
	{
		prev = last;
		last = last->next;
	}
	prev->next = NULL;
	last->next = *stack;
	*stack = last;
	return (1);
}

void	ra(t_stack **a)
{
	if (rotate_stack(a))
		write(1, "ra\n", 3);
}

void	rb(t_stack **b)
{
	if (rotate_stack(b))
		write(1, "rb\n", 3);
}

void	rr(t_stack **a, t_stack **b)
{
	int	changed;

	changed = 0;
	if (rotate_stack(a))
		changed = 1;
	if (rotate_stack(b))
		changed = 1;
	if (changed)
		write(1, "rr\n", 3);
}

void	rra(t_stack **a)
{
	if (reverse_rotate_stack(a))
		write(1, "rra\n", 4);
}

void	rrb(t_stack **b)
{
	if (reverse_rotate_stack(b))
		write(1, "rrb\n", 4);
}

void	rrr(t_stack **a, t_stack **b)
{
	int	changed;

	changed = 0;
	if (reverse_rotate_stack(a))
		changed = 1;
	if (reverse_rotate_stack(b))
		changed = 1;
	if (changed)
		write(1, "rrr\n", 4);
}
