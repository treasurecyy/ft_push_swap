#include "push_swap.h"

int main(int argc, char **argv)
{
	long *stack_a;
	long *stack_b;
	int size_a;
	int size_b;

	size_a = argc - 1;
	size_b = 0;
	stack_a = ft_calloc(size_a + size_b, sizeof(long));
	stack_b = ft_calloc(size_a + size_b, sizeof(long));
	if (!stack_a || !stack_b)
	{
		free(stack_a);
		free(stack_b);
		return (1);
	}
	if (is_valid(stack_a, argc, argv))
		push_swap(stack_a, &size_a, stack_b, &size_b);
	else
		write(2, "Error\n", 6);
	free(stack_a);
	free(stack_b);
	return (0);
}

void push_swap(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	if (*size_a == 2)
		sort_2(stack_a, *size_a);
	else if (*size_a == 3)
		sort_3(stack_a, *size_a);
	else if (*size_a == 4)
		sort_4(stack_a, size_a, stack_b, size_b);
	else if (*size_a == 5)
		sort_5(stack_a, size_a, stack_b, size_b);
	else if (*size_a > 5)
		radix_sort(stack_a, size_a, stack_b, size_b);
}