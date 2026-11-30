#include "push_swap.h"

static int	get_max_bits(int c);
static void	handle_top_num(t_ctx *c, int bit);
static void	put_b_back_a(t_ctx *c);
static void	radix_pass(t_ctx *c, int bit, int total);

void	radix_sort(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	t_ctx	c;
	int		max_bits;
	int		bit;

	if (is_sorted(stack_a, *size_a))
		return ;
	c.a = stack_a;
	c.b = stack_b;
	c.size_a = size_a;
	c.size_b = size_b;
	if (!init_ranks(&c))
		return ;
	max_bits = get_max_bits(*size_a - 1);
	bit = 0;
	while (bit < max_bits)
	{
		radix_pass(&c, bit, *size_a);
		bit++;
	}
	free_ranks(&c);
}

static void	radix_pass(t_ctx *c, int bit, int total)
{
	int	i;

	i = 0;
	while (i < total)
	{
		handle_top_num(c, bit);
		i++;
	}
	put_b_back_a(c);
}

static void	put_b_back_a(t_ctx *c)
{
	while (*c->size_b > 0)
	{
		pa(c->a, c->size_a, c->b, c->size_b);
		rank_pa(c->rank_a, c->size_a, c->rank_b, c->size_b);
	}
}

static void	handle_top_num(t_ctx *c, int bit)
{
	if (((c->rank_a[0] >> bit) & 1) == 0)
	{
		pb(c->a, c->size_a, c->b, c->size_b);
		rank_pb(c->rank_a, c->size_a, c->rank_b, c->size_b);
	}
	else
	{
		ra(c->a, *c->size_a);
		rotate(c->rank_a, *c->size_a);
	}
}

static int	get_max_bits(int c)
{
	int	bit;

	bit = 0;
	while (c != 0)
	{
		bit += 1;
		c = c >> 1;
	}
	return (bit);
}
