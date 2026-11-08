#include "libft.h"

void swap(long *stack, int size);
void rotate(long *stack, int size);

void sa(long *stack_a, int size_a)
{
	swap(stack_a, size_a);
	ft_printf("sa\n");
}
void sb(long *stack_b, int size_b)
{
	swap(stack_b, size_b);
	ft_printf("sb\n");
}

void ss(long *stack_a, int size_a, long *stack_b, int size_b)
{
	swap(stack_a, size_a);
	swap(stack_b, size_b);
	ft_printf("ss\n");
}

void ra(long *stack_a, int size_a)
{
	rotate(stack_a, size_a);
	ft_printf("ra\n");
}

void rb(long *stack_b, int size_b)
{
	rotate(stack_b, size_b);
	ft_printf("rb\n");
}
