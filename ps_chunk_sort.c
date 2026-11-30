#include "push_swap.h"

static void	put_a_to_b(t_ctx *c);
static void	push_chunk(t_ctx *c, int start, int end);
static int	handle_top_num(t_ctx *c, int start, int end);
static void	put_b_back_a(t_ctx *c);

void	chunk_sort(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	t_ctx	c;

	if (is_sorted(stack_a, *size_a))
		return ;
	c.a = stack_a;
	c.b = stack_b;
	c.size_a = size_a;
	c.size_b = size_b;
	if (!init_ranks(&c))
		return ;
	put_a_to_b(&c);
	put_b_back_a(&c);
	free_ranks(&c);
}

static void	put_a_to_b(t_ctx *c)
{
	int	total;
	int	chunk_size;
	int	start;
	int	end;

	total = *c->size_a;
	chunk_size = get_chunk_size(total);
	start = 0;
	while (start < total)
	{
		end = start + chunk_size - 1;
		if (end >= total)
			end = total - 1;
		push_chunk(c, start, end);
		start += chunk_size;
	}
}

static void	push_chunk(t_ctx *c, int start, int end)
{
	int	pushed;

	pushed = 0;
	while (pushed < end - start + 1)
		pushed += handle_top_num(c, start, end);
}

static int	handle_top_num(t_ctx *c, int start, int end)
{
	if (c->rank_a[0] >= start && c->rank_a[0] <= end)
	{
		pb(c->a, c->size_a, c->b, c->size_b);
		rank_pb(c->rank_a, c->size_a, c->rank_b, c->size_b);
		return (1);
	}
	ra(c->a, *c->size_a);
	rotate(c->rank_a, *c->size_a);
	return (0);
}

static void	put_b_back_a(t_ctx *c)
{
	int	index_max_num;

	while (*c->size_b > 0)
	{
		index_max_num = find_index_max(c->b, *c->size_b);
		if (index_max_num > (*c->size_b / 2))
			rrb_to_the_top(c->b, *c->size_b, index_max_num);
		else
			rb_to_the_top(c->b, *c->size_b, index_max_num);
		pa(c->a, c->size_a, c->b, c->size_b);
		rank_pa(c->rank_a, c->size_a, c->rank_b, c->size_b);
	}
}
