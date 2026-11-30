#include "push_swap.h"

double compute_disorder(long *stack_a, int size_a)
{
	int mistakes;
	int total_pairs;
	int i;
	int j;

	mistakes = 0;
	total_pairs = 0;
	i = 0;
	while (i < size_a - 1)
	{
		j = i + 1;
		while (j < size_a - 1)
		{
			total_pairs += 1;
			if (stack_a[i] > stack_a[j])
				mistakes += 1;
			j++;
		}
		i++;
	}
	return ((double)(mistakes / total_pairs));
}
/*#include <stdio.h>
int main(void)
{
	long stack_a[] = {3, 4, 5, 2, 1};
	int size_a = 5;
	printf("%f", compute_disorder(stack_a, size_a));
	return 0;
}*/