#include "push_swap.h"

void	adaptive_sort(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	double	disorder;

	disorder = compute_disorder(stack_a, *size_a);
	if (disorder < 0.2)
		selection_sort(stack_a, size_a, stack_b, size_b);
	else if (disorder < 0.5)
		chunk_sort(stack_a, size_a, stack_b, size_b);
	else
		radix_sort(stack_a, size_a, stack_b, size_b);
}