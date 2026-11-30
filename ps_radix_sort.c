#include "push_swap.h"

static int get_max_bits(int c);
static void handle_top_num(long *rank_num_a, long *rank_num_b,
						   long *stack_a, int *size_a, long *stack_b, int *size_b, int j);
static void put_b_back_a(long *rank_num_a, long *rank_num_b,
						 long *stack_a, int *size_a, long *stack_b, int *size_b);

void radix_sort(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	int total_size;
	long *rank_num_a;
	long *rank_num_b;
	int max_bits;
	int i;
	int j;

	total_size = *size_a;
	if (!is_sorted(stack_a, *size_a))
	{
		rank_num_a = ft_calloc(total_size, sizeof(long));
		rank_num_b = ft_calloc(total_size, sizeof(long));
		fill_rank_num_a(rank_num_a, stack_a, total_size);
		// int k = 0;
		// ft_printf("rank\n");
		// while (k < *size_a)
		// {
		// 	ft_printf("%d", rank_num_a[k]);
		// 	k++;
		// }
		max_bits = get_max_bits(total_size - 1);
		// ft_printf("\n max_bits: %d\n", max_bits);
		j = 0;
		while (j < max_bits)
		{
			i = 0;
			while (i < total_size)
			{
				handle_top_num(rank_num_a, rank_num_b, stack_a, size_a, stack_b, size_b, j);
				// printf("rank top = %ld, bit = %d\n",
				// 	   rank_num_a[0],
				// 	   (int)((rank_num_a[0] >> j) & 1));
				i++;
			}
			put_b_back_a(rank_num_a, rank_num_b, stack_a, size_a, stack_b, size_b);
			j++;
		}
		free(rank_num_a);
		free(rank_num_b);
	}
}

static void put_b_back_a(long *rank_num_a, long *rank_num_b,
						 long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	while (*size_b > 0)
	{
		pa(stack_a, size_a, stack_b, size_b);
		rank_pa(rank_num_a, size_a, rank_num_b, size_b);
	}
}

static void handle_top_num(long *rank_num_a, long *rank_num_b,
						   long *stack_a, int *size_a, long *stack_b, int *size_b, int j)
{
	if (((rank_num_a[0] >> j) & 1) == 0)
	{
		pb(stack_a, size_a, stack_b, size_b);
		rank_pb(rank_num_a, size_a, rank_num_b, size_b);
	}
	else
	{
		ra(stack_a, *size_a);
		rotate(rank_num_a, *size_a);
	}
}

static int get_max_bits(int c)
{
	int bit;

	bit = 0;
	while (c != 0)
	{
		bit += 1;
		c = c >> 1;
	}
	return (bit);
}

/*#include <stdio.h>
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
}*/