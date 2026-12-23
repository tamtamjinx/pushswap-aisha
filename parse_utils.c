#include "push_swap.h"

static int	parse_digits(const char *str, int *i, int sign,
		unsigned long long *value)
{
	unsigned long long	limit;
	unsigned long long	digit;

	limit = 2147483647;
	if (sign == -1)
		limit = 2147483648;
	while (str[*i])
	{
		if (str[*i] < '0' || str[*i] > '9')
			return (0);
		digit = str[*i] - '0';
		if (*value > (limit - digit) / 10)
			return (0);
		*value = (*value * 10) + digit;
		(*i)++;
	}
	return (1);
}

int	parse_number(const char *str, int *number)
{
	int					i;
	int					sign;
	unsigned long long	value;

	if (!str || !number)
		return (0);
	i = 0;
	sign = 1;
	value = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!str[i] || !parse_digits(str, &i, sign, &value))
		return (0);
	if (sign == -1 && value == 2147483648)
		*number = -2147483647 - 1;
	else
		*number = (int)value * sign;
	return (1);
}

int	has_duplicate(t_stack *stack, int number)
{
	while (stack)
	{
		if (stack->value == number)
			return (1);
		stack = stack->next;
	}
	return (0);
}

t_stack	*create_node(int value)
{
	t_stack	*new_node;

	new_node = malloc(sizeof(t_stack));
	if (!new_node)
		return (NULL);
	new_node->value = value;
	new_node->index = 0;
	new_node->next = NULL;
	return (new_node);
}

void	stack_add_back(t_stack **stack, t_stack **last,
		t_stack *new_node)
{
	if (!*stack)
		*stack = new_node;
	else
		(*last)->next = new_node;
	*last = new_node;
}

void	free_stack(t_stack **stack)
{
	t_stack	*temp;

	if (!stack)
		return ;
	while (*stack)
	{
		temp = (*stack)->next;
		free(*stack);
		*stack = temp;
	}
}

void	free_split(char **tokens)
{
	int	i;

	if (!tokens)
		return ;
	i = 0;
	while (tokens[i])
	{
		free(tokens[i]);
		i++;
	}
	free(tokens);
}
