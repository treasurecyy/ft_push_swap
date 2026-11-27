#ifndef PUSH_SWAP_H
#define PUSH_SWAP_H

#include "libft.h"
#include "ft_printf.h"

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

void swap(long *stack, int size);

void push(long *stack_a, int *size_a, long *stack_b, int *size_b);

void rotate(long *stack, int size);

void reverse_rotate(long *stack, int size);

int is_sorted(long *stack, int size);

void sa(long *stack_a, int size_a);

void sb(long *stack_b, int size_b);

void ss(long *stack_a, int size_a, long *stack_b, int size_b);

void ra(long *stack_a, int size_a);

void rb(long *stack_b, int size_b);

void rr(long *stack_a, int size_a, long *stack_b, int size_b);

void rra(long *stack_a, int size_a);

void rrb(long *stack_b, int size_b);

void rrr(long *stack_a, int size_a, long *stack_b, int size_b);

void pa(long *stack_a, int *size_a, long *stack_b, int *size_b);

void pb(long *stack_a, int *size_a, long *stack_b, int *size_b);

void sort_2(long *stack_a, int size_a);

void sort_3(long *stack_a, int size_a);

int is_smallest(int c, long *stack, int size);

void sort_4(long *stack_a, int *size_a, long *stack_b, int *size_b);

void sort_5(long *stack_a, int *size_a, long *stack_b, int *size_b);

void radix_sort(long *stack_a, int *size_a, long *stack_b, int *size_b);

void fill_rank_num_a(long *rank_num_a, long *stack_a, int total_size);

void put_b_back_a(long *rank_num_a, long *rank_num_b,
				  long *stack_a, int *size_a, long *stack_b, int *size_b);

void handle_top_num(long *rank_num_a, long *rank_num_b,
					long *stack_a, int *size_a, long *stack_b, int *size_b, int j);

long get_rank(long c, long *stack, int size);

int get_max_bits(int c);

int parse_flags(int argc, char **argv, t_config *cfg);

int parse_numbers(long *stack, int count, char **args);

void push_swap(long *stack_a, int *size_a, long *stack_b, int *size_b);

void rank_pa(long *rank_num_a, int *size_a, long *rank_num_b, int *size_b);

void rank_pb(long *rank_num_a, int *size_a, long *rank_num_b, int *size_b);

#endif