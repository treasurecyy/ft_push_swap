#include "push_swap.h"

int get_chunk_size(int size)
{
	int chunk_size;

	chunk_size = 1;
	while (chunk_size * chunk_size < size)
	{
		chunk_size++;
	}
	return (chunk_size);
}

int find_index_max(long *stack, int size)
{
	int i;
	int index_max;

	i = 1;
	index_max = 0;
	while (i < size)
	{
		if (stack[i] > stack[index_max])
			index_max = i;
		i++;
	}
	return (index_max);
}

void rrb_to_the_top(long *stack, int size, int index)
{
	int count;
	count = size - index;
	while (count > 0)
	{
		rrb(stack, size);
		count--;
	}
}

void rb_to_the_top(long *stack, int size, int index)
{
	while (index > 0)
	{
		rb(stack, size);
		index--;
	}
}
