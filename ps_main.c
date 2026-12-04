#include "push_swap.h"

static int	print_error(void)
{
	write(2, "Error\n", 6);
	return (1);
}

static void	sort_and_bench(long *stack_a, long *stack_b, int count,
		t_config *cfg)
{
	int		size_a;
	int		size_b;
	double	disorder;

	size_a = count;
	size_b = 0;
	disorder = 0;
	if (cfg->bench && count > 1)
		disorder = compute_disorder(stack_a, count);
	push_swap(stack_a, &size_a, stack_b, &size_b);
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

void	push_swap(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	if (*size_a == 2)
		sort_2(stack_a, *size_a);
	else if (*size_a == 3)
		sort_3(stack_a, *size_a);
	else if (*size_a == 4)
		sort_4(stack_a, size_a, stack_b, size_b);
	else if (*size_a == 5)
		sort_5(stack_a, size_a, stack_b, size_b);
	else if (*size_a > 5)
		radix_sort(stack_a, size_a, stack_b, size_b);
}
