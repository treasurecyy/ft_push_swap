#include "push_swap.h"

int find_index_min(long *stack, int size);
void rra_to_the_top(long *stack_a, int size_a, int index_min_num);
void ra_to_the_top(long *stack_a, int size_a, int index_min_num);
void pa_all_b(long *stack_a, int *size_a, long *stack_b, int *size_b);

void selection_sort(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	int index_min_num;

	while (*size_a > 0)
	{
		index_min_num = find_index_min(stack_a, *size_a);
		if (index_min_num > (*size_a / 2))
			rra_to_the_top(stack_a, *size_a, index_min_num);
		else
			ra_to_the_top(stack_a, *size_a, index_min_num);
		pb(stack_a, size_a, stack_b, size_b);
	}
	pa_all_b(stack_a, size_a, stack_b, size_b);
}

int find_index_min(long *stack, int size)
{
	int i;
	int index_min;

	i = 1;
	index_min = 0;
	while (i < size)
	{
		if (stack[i] < stack[index_min])
			index_min = i;
		i++;
	}
	return (index_min);
}

void rra_to_the_top(long *stack_a, int size_a, int index_min_num)
{
	int count;
	count = size_a - index_min_num;
	while (count > 0)
	{
		rra(stack_a, size_a);
		count--;
	}
}

void ra_to_the_top(long *stack_a, int size_a, int index_min_num)
{
	while (index_min_num > 0)
	{
		ra(stack_a, size_a);
		index_min_num--;
	}
}

void pa_all_b(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	while (*size_b > 0)
	{
		pa(stack_a, size_a, stack_b, size_b);
	}
}

#include <stdio.h>
int main(void)
{
	long stack_a[] = {5, 3, 2, 4, 1, 9};
	int size_a = 6;
	long stack_b[6];
	int size_b = 0;
	selection_sort(stack_a, &size_a, stack_b, &size_b);

	printf("\nsorted stack:\n");
	int i = 0;
	while (i < size_a)
	{
		printf("%ld", stack_a[i]);
		i++;
	}
	printf("\n");
	return 0;
}