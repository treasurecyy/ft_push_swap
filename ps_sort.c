#include "push_swap.h"

/*2numbers*/

void sort_2(long *stack_a, int size_a)
{
	if (stack_a[0] > stack_a[1])
		sa(stack_a, size_a);
}

/*3numbers*/

void sort_3(long *stack_a, int size_a)
{
	if (!is_sorted(stack_a, size_a))
	{
		if (stack_a[0] < stack_a[1] && stack_a[1] > stack_a[2] && stack_a[0] < stack_a[2])
		{
			rra(stack_a, size_a);
			sa(stack_a, size_a);
		}
		else if (stack_a[0] > stack_a[1] && stack_a[1] < stack_a[2] && stack_a[0] < stack_a[2])
			sa(stack_a, size_a);
		else if (stack_a[0] < stack_a[1] && stack_a[1] > stack_a[2] && stack_a[0] > stack_a[2])
			rra(stack_a, size_a);
		else if (stack_a[0] > stack_a[1] && stack_a[1] < stack_a[2] && stack_a[0] > stack_a[2])
			ra(stack_a, size_a);
		else if (stack_a[0] > stack_a[1] && stack_a[1] > stack_a[2] && stack_a[0] > stack_a[2])
		{
			sa(stack_a, size_a);
			rra(stack_a, size_a);
		}
	}
}

/*4numbers*/

void sort_4(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	if (!is_sorted(stack_a, *size_a))
	{
		if (is_smallest(stack_a[0], stack_a, *size_a))
		{
			pb(stack_a, size_a, stack_b, size_b);
			sort_3(stack_a, *size_a);
			pa(stack_a, size_a, stack_b, size_b);
		}
		else if (is_smallest(stack_a[1], stack_a, *size_a))
		{
			sa(stack_a, *size_a);
			pb(stack_a, size_a, stack_b, size_b);
			sort_3(stack_a, *size_a);
			pa(stack_a, size_a, stack_b, size_b);
		}
		else if (is_smallest(stack_a[2], stack_a, *size_a))
		{
			ra(stack_a, *size_a);
			ra(stack_a, *size_a);
			pb(stack_a, size_a, stack_b, size_b);
			sort_3(stack_a, *size_a);
			pa(stack_a, size_a, stack_b, size_b);
		}
		else if (is_smallest(stack_a[3], stack_a, *size_a))
		{
			rra(stack_a, *size_a);
			pb(stack_a, size_a, stack_b, size_b);
			sort_3(stack_a, *size_a);
			pa(stack_a, size_a, stack_b, size_b);
		}
	}
}

/*5numbers*/

void sort_5(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	if (!is_sorted(stack_a, *size_a))
	{
		if (is_smallest(stack_a[0], stack_a, *size_a))
		{
			pb(stack_a, size_a, stack_b, size_b);
			sort_4(stack_a, size_a, stack_b, size_b);
			pa(stack_a, size_a, stack_b, size_b);
		}
		else if (is_smallest(stack_a[1], stack_a, *size_a))
		{
			sa(stack_a, *size_a);
			pb(stack_a, size_a, stack_b, size_b);
			sort_4(stack_a, size_a, stack_b, size_b);
			pa(stack_a, size_a, stack_b, size_b);
		}
		else if (is_smallest(stack_a[2], stack_a, *size_a))
		{
			ra(stack_a, *size_a);
			ra(stack_a, *size_a);
			pb(stack_a, size_a, stack_b, size_b);
			sort_4(stack_a, size_a, stack_b, size_b);
			pa(stack_a, size_a, stack_b, size_b);
		}
		else if (is_smallest(stack_a[3], stack_a, *size_a))
		{
			rra(stack_a, *size_a);
			rra(stack_a, *size_a);
			pb(stack_a, size_a, stack_b, size_b);
			sort_4(stack_a, size_a, stack_b, size_b);
			pa(stack_a, size_a, stack_b, size_b);
		}
		else if (is_smallest(stack_a[4], stack_a, *size_a))
		{
			rra(stack_a, *size_a);
			pb(stack_a, size_a, stack_b, size_b);
			sort_4(stack_a, size_a, stack_b, size_b);
			pa(stack_a, size_a, stack_b, size_b);
		}
	}
}

int is_smallest(int c, long *stack, int size)
{
	int i;

	i = 0;
	while (i < size)
	{
		if (c > stack[i])
			return (0);
		i++;
	}
	return (1);
}

/*int main(void)
{
	long stack_a[] = {5, 3, 2, 4, 1};
	int size_a = 5;
	long stack_b[5];
	int size_b = 0;
	sort_5(stack_a, &size_a, stack_b, &size_b);

	return 0;
}*/