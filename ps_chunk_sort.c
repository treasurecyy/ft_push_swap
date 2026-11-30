#include "push_swap.h"

static void put_a_to_b(long *stack_a, int *size_a,
					   long *stack_b, int *size_b,
					   int total_size,
					   long *rank_num_a, long *rank_num_b);
static int handle_top_num(long *rank_num_a, long *rank_num_b,
						  long *stack_a, int *size_a,
						  long *stack_b, int *size_b,
						  int start, int end);
static void put_b_back_a(long *rank_num_a, long *rank_num_b,
						 long *stack_a, int *size_a,
						 long *stack_b, int *size_b);

void chunk_sort(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	int total_size;
	long *rank_num_a;
	long *rank_num_b;

	total_size = *size_a;
	if (!is_sorted(stack_a, *size_a))
	{
		rank_num_a = ft_calloc(total_size, sizeof(long));
		rank_num_b = ft_calloc(total_size, sizeof(long));
		fill_rank_num_a(rank_num_a, stack_a, total_size);
		put_a_to_b(stack_a, size_a,
				   stack_b, size_b,
				   total_size,
				   rank_num_a, rank_num_b);
		put_b_back_a(rank_num_a, rank_num_b,
					 stack_a, size_a,
					 stack_b, size_b);
		free(rank_num_a);
		free(rank_num_b);
	}
}

static void put_a_to_b(long *stack_a, int *size_a,
					   long *stack_b, int *size_b,
					   int total_size,
					   long *rank_num_a, long *rank_num_b)
{
	int i;
	int chunk_size;
	int chunk_num;
	int start;
	int end;
	int target_count;
	int pushed_count;

	chunk_size = get_chunk_size(*size_a);
	chunk_num = (*size_a + chunk_size - 1) / chunk_size;
	i = 0;
	while (i < chunk_num)
	{
		start = i * chunk_size;
		end = start + chunk_size - 1;
		if (end >= total_size)
			end = total_size - 1;
		target_count = end - start + 1;
		pushed_count = 0;
		while (pushed_count < target_count)
		{
			if (handle_top_num(rank_num_a, rank_num_b,
							   stack_a, size_a,
							   stack_b, size_b,
							   start, end))
				pushed_count++;
		}
		i++;
	}
}

static int handle_top_num(long *rank_num_a, long *rank_num_b,
						  long *stack_a, int *size_a,
						  long *stack_b, int *size_b,
						  int start, int end)
{
	if (rank_num_a[0] >= start && rank_num_a[0] <= end)
	{
		pb(stack_a, size_a, stack_b, size_b);
		rank_pb(rank_num_a, size_a, rank_num_b, size_b);
		return (1);
	}
	else
	{
		ra(stack_a, *size_a);
		rotate(rank_num_a, *size_a);
		return (0);
	}
}

static void put_b_back_a(long *rank_num_a, long *rank_num_b,
						 long *stack_a, int *size_a,
						 long *stack_b, int *size_b)
{
	int index_max_num;

	while (*size_b > 0)
	{
		index_max_num = find_index_max(stack_b, *size_b);
		if (index_max_num > (*size_b / 2))
			rrb_to_the_top(stack_b, *size_b, index_max_num);
		else
			rb_to_the_top(stack_b, *size_b, index_max_num);
		pa(stack_a, size_a, stack_b, size_b);
		rank_pa(rank_num_a, size_a, rank_num_b, size_b);
	}
}

/*#include <stdio.h>
int main(void)
{
	long stack_a[] = {5, 3, 2, 4, 1, 9};
	int size_a = 6;
	long stack_b[6];
	int size_b = 0;
	chunk_sort(stack_a, &size_a, stack_b, &size_b);

	printf("\nsorted stack:\n");
	int i = 0;
	while (i < size_a)
	{
		printf("%ld", stack_a[i]);
		i++;
	}
	printf("\n");
	return 0;
}*/