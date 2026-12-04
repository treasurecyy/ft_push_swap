#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"
# include "ft_printf.h"

typedef enum e_strategy
{
	STRAT_NONE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX,
	STRAT_ADAPTIVE
}	t_strategy;

typedef struct s_config
{
	t_strategy	strategy;
	int			bench;
}	t_config;

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR,
	OP_COUNT
}	t_op;

typedef struct s_ctx
{
	long	*a;
	long	*b;
	int		*size_a;
	int		*size_b;
	long	*rank_a;
	long	*rank_b;
}	t_ctx;

void	swap(long *stack, int size);

void	push(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	rotate(long *stack, int size);

void	reverse_rotate(long *stack, int size);

int		is_sorted(long *stack, int size);

void	sa(long *stack_a, int size_a);

void	sb(long *stack_b, int size_b);

void	ss(long *stack_a, int size_a, long *stack_b, int size_b);

void	ra(long *stack_a, int size_a);

void	rb(long *stack_b, int size_b);

void	rr(long *stack_a, int size_a, long *stack_b, int size_b);

void	rra(long *stack_a, int size_a);

void	rrb(long *stack_b, int size_b);

void	rrr(long *stack_a, int size_a, long *stack_b, int size_b);

void	pa(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	pb(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	sort_2(long *stack_a, int size_a);

void	sort_3(long *stack_a, int size_a);

int		is_smallest(int c, long *stack, int size);

void	sort_4(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	sort_5(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	radix_sort(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	fill_rank_num_a(long *rank_num_a, long *stack_a, int total_size);

long	get_rank(long c, long *stack, int size);

int		init_ranks(t_ctx *c);

void	free_ranks(t_ctx *c);

int		parse_flags(int argc, char **argv, t_config *cfg);

int		parse_numbers(long *stack, int count, char **args);

void	push_swap(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	rank_pa(long *rank_num_a, int *size_a, long *rank_num_b, int *size_b);

void	rank_pb(long *rank_num_a, int *size_a, long *rank_num_b, int *size_b);

void	selection_sort(long *stack_a, int *size_a, long *stack_b, int *size_b);

int		find_index_min(long *stack, int size);

void	rra_to_the_top(long *stack, int size, int index);

void	ra_to_the_top(long *stack, int size, int index);

void	pa_all_b(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	chunk_sort(long *stack_a, int *size_a, long *stack_b, int *size_b);

int		get_chunk_size(int size);

int		find_index_max(long *stack, int size);

void	rrb_to_the_top(long *stack, int size, int index);

void	rb_to_the_top(long *stack, int size, int index);

double	compute_disorder(long *stack_a, int size_a);

void	adaptive_sort(long *stack_a, int *size_a, long *stack_b, int *size_b);

void	count_op(t_op op);

int		*op_counts(void);

int		total_ops(void);

void	bench_str(const char *s);

void	bench_num(long n);

void	bench_disorder(double disorder);

void	print_bench(t_config *cfg, double disorder);

#endif