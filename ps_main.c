#include "push_swap.h"

static int	print_error(void)
{
	write(2, "Error\n", 6);
	return (1);
}

static void	sort_and_bench(long *stack_a, long *stack_b, int count,
		t_config *cfg)
{
	t_ctx	c;
	int		size_a;
	int		size_b;
	double	disorder;

	size_a = count;
	size_b = 0;
	c.a = stack_a;
	c.b = stack_b;
	c.size_a = &size_a;
	c.size_b = &size_b;
	disorder = 0;
	if (cfg->bench && count > 1)
		disorder = compute_disorder(stack_a, count);
	push_swap(&c, cfg->strategy);
	if (cfg->bench)
		print_bench(cfg, disorder);
}

static int	run_push_swap(int count, char **args, t_config *cfg)
{
	long	*stack_a;
	long	*stack_b;
	int		ret;

	stack_a = ft_calloc(count, sizeof(long));
	stack_b = ft_calloc(count, sizeof(long));
	ret = 0;
	if (!stack_a || !stack_b)
		ret = 1;
	else if (parse_numbers(stack_a, count, args))
		sort_and_bench(stack_a, stack_b, count, cfg);
	else
		ret = print_error();
	free(stack_a);
	free(stack_b);
	return (ret);
}

int	main(int argc, char **argv)
{
	t_config	cfg;
	int			start;

	start = parse_flags(argc, argv, &cfg);
	if (start < 0)
		return (print_error());
	if (argc - start <= 0)
		return (0);
	return (run_push_swap(argc - start, argv + start, &cfg));
}

void	push_swap(t_ctx *c, t_strategy strategy)
{
	if (strategy == STRAT_SIMPLE)
		selection_sort(c->a, c->size_a, c->b, c->size_b);
	else if (strategy == STRAT_MEDIUM)
		chunk_sort(c->a, c->size_a, c->b, c->size_b);
	else if (strategy == STRAT_COMPLEX)
		radix_sort(c->a, c->size_a, c->b, c->size_b);
	else
		adaptive_sort(c->a, c->size_a, c->b, c->size_b);
}
