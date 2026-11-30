#include "push_swap.h"

long	get_rank(long c, long *stack, int size)
{
	int		i;
	long	rank;

	i = 0;
	rank = 0;
	while (i < size)
	{
		if (stack[i] < c)
			rank += 1;
		i++;
	}
	return (rank);
}

void	fill_rank_num_a(long *rank_num_a, long *stack_a, int total_size)
{
	int	i;

	i = 0;
	while (i < total_size)
	{
		rank_num_a[i] = get_rank(stack_a[i], stack_a, total_size);
		i++;
	}
}

int	init_ranks(t_ctx *c)
{
	int	n;

	n = *c->size_a;
	c->rank_a = ft_calloc(n, sizeof(long));
	c->rank_b = ft_calloc(n, sizeof(long));
	if (!c->rank_a || !c->rank_b)
	{
		free_ranks(c);
		return (0);
	}
	fill_rank_num_a(c->rank_a, c->a, n);
	return (1);
}

void	free_ranks(t_ctx *c)
{
	free(c->rank_a);
	free(c->rank_b);
}
