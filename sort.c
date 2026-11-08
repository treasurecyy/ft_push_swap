#include "libft.h"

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

/*2numbers*/

void sort_2(long *stack_a, int size_a)
{
	if (stack_a[0] > stack_a[1])
		sa(stack_a, size_a);
}

void sort_3(long *stack_a, int size_a, long *stack_b, int size_b)
{
}