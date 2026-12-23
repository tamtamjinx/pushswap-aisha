#include "push_swap.h"

static int	stack_size(t_stack *stack)
{
	int	size;

	size = 0;
	while (stack)
	{
		size++;
		stack = stack->next;
	}
	return (size);
}

static int	is_sorted(t_stack *a)
{
	while (a && a->next)
	{
		if (a->value > a->next->value)
			return (0);
		a = a->next;
	}
	return (1);
}

static int	find_min_position(t_stack *a)
{
	int	min;
	int	position;
	int	min_position;

	min = a->value;
	position = 0;
	min_position = 0;
	while (a)
	{
		if (a->value < min)
		{
			min = a->value;
			min_position = position;
		}
		position++;
		a = a->next;
	}
	return (min_position);
}

static void	move_min_to_top(t_stack **a, int position)
{
	int	size;

	size = stack_size(*a);
	if (position <= size / 2)
	{
		while (position > 0)
		{
			ra(a);
			position--;
		}
	}
	else
	{
		while (position < size)
		{
			rra(a);
			position++;
		}
	}
}

static void	sort_three(t_stack **a)
{
	int	first;
	int	second;
	int	third;

	if (!a || !*a || !(*a)->next)
		return ;
	if (!(*a)->next->next)
	{
		if ((*a)->value > (*a)->next->value)
			sa(a);
		return ;
	}
	first = (*a)->value;
	second = (*a)->next->value;
	third = (*a)->next->next->value;
	if (first > second && second < third && first < third)
		sa(a);
	else if (first > second && second > third)
	{
		sa(a);
		rra(a);
	}
	else if (first > second && second < third && first > third)
		ra(a);
	else if (first < second && second > third && first < third)
	{
		sa(a);
		ra(a);
	}
	else if (first < second && second > third && first > third)
		rra(a);
}

void	sort_simple(t_stack **a, t_stack **b)
{
	int	position;

	if (!a || !b || !*a || is_sorted(*a))
		return ;
	while (stack_size(*a) > 3)
	{
		position = find_min_position(*a);
		move_min_to_top(a, position);
		pb(a, b);
	}
	sort_three(a);
	while (*b)
		pa(a, b);
}
