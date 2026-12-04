#include "push_swap.h"

void	sa(long *stack_a, int size_a)
{
	swap(stack_a, size_a);
	count_op(OP_SA);
	ft_printf("sa\n");
}
void	sb(long *stack_b, int size_b)
{
	swap(stack_b, size_b);
	count_op(OP_SB);
	ft_printf("sb\n");
}

void	ss(long *stack_a, int size_a, long *stack_b, int size_b)
{
	swap(stack_a, size_a);
	swap(stack_b, size_b);
	count_op(OP_SS);
	ft_printf("ss\n");
}

void	ra(long *stack_a, int size_a)
{
	rotate(stack_a, size_a);
	count_op(OP_RA);
	ft_printf("ra\n");
}

void	rb(long *stack_b, int size_b)
{
	rotate(stack_b, size_b);
	count_op(OP_RB);
	ft_printf("rb\n");
}
