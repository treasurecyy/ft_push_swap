#include "push_swap.h"

void	pa(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	push(stack_a, size_a, stack_b, size_b);
	count_op(OP_PA);
	ft_printf("pa\n");
}

void	pb(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	push(stack_b, size_b, stack_a, size_a);
	count_op(OP_PB);
	ft_printf("pb\n");
}

void	rank_pa(long *rank_num_a, int *size_a, long *rank_num_b, int *size_b)
{
	ft_memmove((rank_num_a + 1), rank_num_a, sizeof(long) * (*size_a - 1));
	rank_num_a[0] = rank_num_b[0];
	ft_memmove(rank_num_b, (rank_num_b + 1), sizeof(long) * (*size_b));
}

void	rank_pb(long *rank_num_a, int *size_a, long *rank_num_b, int *size_b)
{
	rank_pa(rank_num_b, size_b, rank_num_a, size_a);
}