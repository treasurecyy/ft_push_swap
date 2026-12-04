#include "push_swap.h"

static const char	*strategy_name(t_strategy strategy)
{
	if (strategy == STRAT_SIMPLE)
		return ("Simple");
	if (strategy == STRAT_MEDIUM)
		return ("Medium");
	if (strategy == STRAT_COMPLEX)
		return ("Complex");
	return ("Adaptive");
}

static const char	*complexity(t_strategy strategy, double disorder)
{
	if (strategy == STRAT_ADAPTIVE)
	{
		if (disorder < 0.2)
			strategy = STRAT_SIMPLE;
		else if (disorder < 0.5)
			strategy = STRAT_MEDIUM;
		else
			strategy = STRAT_COMPLEX;
	}
	if (strategy == STRAT_SIMPLE)
		return ("O(n\xc2\xb2)");
	if (strategy == STRAT_MEDIUM)
		return ("O(n\xe2\x88\x9a" "n)");
	return ("O(n log n)");
}

static void	counts_line(int from, int to)
{
	static const char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr"};
	int					i;

	bench_str("[bench] ");
	i = from;
	while (i < to)
	{
		bench_str(names[i]);
		bench_str(": ");
		bench_num(op_counts()[i]);
		if (i < to - 1)
			bench_str(" ");
		i++;
	}
	bench_str("\n");
}

void	print_bench(t_config *cfg, double disorder)
{
	bench_str("[bench] disorder: ");
	bench_disorder(disorder);
	bench_str("%\n[bench] strategy: ");
	bench_str(strategy_name(cfg->strategy));
	bench_str(" / ");
	bench_str(complexity(cfg->strategy, disorder));
	bench_str("\n[bench] total_ops: ");
	bench_num(total_ops());
	bench_str("\n");
	counts_line(OP_SA, OP_RA);
	counts_line(OP_RA, OP_COUNT);
}
