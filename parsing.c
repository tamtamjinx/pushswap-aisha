#include "push_swap.h"

static int	add_token(char *token, t_stack **a, t_stack **last)
{
	int		number;
	t_stack	*new_node;

	if (!parse_number(token, &number))
		return (0);
	if (has_duplicate(*a, number))
		return (0);
	new_node = create_node(number);
	if (!new_node)
		return (0);
	stack_add_back(a, last, new_node);
	return (1);
}

static int	process_argument(char *arg, t_stack **a, t_stack **last)
{
	char	**tokens;
	int		i;

	tokens = ft_split(arg, ' ');
	if (!tokens)
		return (0);
	if (!tokens[0])
	{
		free_split(tokens);
		return (0);
	}
	i = 0;
	while (tokens[i])
	{
		if (!add_token(tokens[i], a, last))
		{
			free_split(tokens);
			return (0);
		}
		i++;
	}
	free_split(tokens);
	return (1);
}

int	parse_args(int argc, char **argv, int first_arg, t_stack **a)
{
	t_stack	*last;
	int		i;

	if (!a || first_arg < 1 || first_arg >= argc)
		return (0);
	*a = NULL;
	last = NULL;
	i = first_arg;
	while (i < argc)
	{
		if (!process_argument(argv[i], a, &last))
		{
			free_stack(a);
			return (0);
		}
		i++;
	}
	return (1);
}
