
#include "push_swap.h"

enum e_strategy
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
};

static int	str_equal(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return (s1[i] == s2[i]);
}

static int	get_strategy(const char *arg)
{
	if (str_equal(arg, "--simple"))
		return (STRAT_SIMPLE);
	if (str_equal(arg, "--medium"))
		return (STRAT_MEDIUM);
	if (str_equal(arg, "--complex"))
		return (STRAT_COMPLEX);
	if (str_equal(arg, "--adaptive"))
		return (STRAT_ADAPTIVE);
	return (-1);
}

static int	parse_options(int argc, char **argv, int *first_arg,
		int *strategy, int *bench)
{
	int	i;
	int	found_strategy;
	int	value;

	i = 1;
	found_strategy = 0;
	*strategy = STRAT_ADAPTIVE;
	*bench = 0;
	while (i < argc)
	{
		if (str_equal(argv[i], "--bench"))
		{
			if (*bench)
				return (0);
			*bench = 1;
		}
		else
		{
			value = get_strategy(argv[i]);
			if (value == -1)
				break ;
			if (found_strategy)
				return (0);
			*strategy = value;
			found_strategy = 1;
		}
		i++;
	}
	*first_arg = i;
	if (i == argc)
		return (0);
	return (1);
}

int	push_swap(int argc, char **argv, t_stack **a, t_stack **b)
{
	int	first_arg;
	int	strategy;
	int	bench;

	if (!a || !b)
		return (0);
	if (!parse_options(argc, argv, &first_arg, &strategy, &bench))
		return (0);
	if (!parse_args(argc, argv, first_arg, a))
		return (0);
	if (strategy == STRAT_SIMPLE)
    sort_simple(a, b);
	else if (strategy == STRAT_MEDIUM)
    sort_medium(a, b);
	else if (strategy == STRAT_COMPLEX)
    sort_complex(a, b);
	else
    sort_adaptive(a, b);
(void)bench;
return (1);
	(void)bench;
	return (1);
}
