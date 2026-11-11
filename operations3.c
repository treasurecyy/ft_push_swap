#include "push_swap.h"

void pa(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	push(stack_a, size_a, stack_b, size_b);
	ft_printf("pa\n");
}

void pb(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	push(stack_b, size_b, stack_a, size_a);
	ft_printf("pa\n");
}