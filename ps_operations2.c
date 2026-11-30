#include "push_swap.h"

void	rr(long *stack_a, int size_a, long *stack_b, int size_b)
{
	rotate(stack_a, size_a);
	rotate(stack_b, size_b);
	ft_printf("rr\n");
}

void	rra(long *stack_a, int size_a)
{
	reverse_rotate(stack_a, size_a);
	ft_printf("rra\n");
}

void	rrb(long *stack_b, int size_b)
{
	reverse_rotate(stack_b, size_b);
	ft_printf("rrb\n");
}

void	rrr(long *stack_a, int size_a, long *stack_b, int size_b)
{
	reverse_rotate(stack_a, size_a);
	reverse_rotate(stack_b, size_b);
	ft_printf("rrr\n");
}