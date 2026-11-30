#include "push_swap.h"

void	swap(long *stack, int size)
{
	long	temp;

	if (size == 0 || size == 1)
		return ;
	temp = stack[0];
	stack[0] = stack[1];
	stack[1] = temp;
}

void	push(long *stack_a, int *size_a, long *stack_b, int *size_b)
{
	if (*size_b == 0)
		return ;
	*size_a += 1;
	ft_memmove((stack_a + 1), stack_a, sizeof(long) * (*size_a - 1));
	stack_a[0] = stack_b[0];
	ft_memmove(stack_b, (stack_b + 1), sizeof(long) * (*size_b - 1));
	*size_b -= 1;
}

void	rotate(long *stack, int size)
{
	int	temp;

	if (size < 2)
		return ;
	temp = stack[0];
	ft_memmove(stack, (stack + 1), sizeof(long) * (size - 1));
	stack[size - 1] = temp;
}

void	reverse_rotate(long *stack, int size)
{
	int	temp;

	if (size < 2)
		return ;
	temp = stack[size - 1];
	ft_memmove((stack + 1), stack, sizeof(long) * (size - 1));
	stack[0] = temp;
}

/*int main(void)
{
	long stack_a[] = {2, 3, 4};
	long stack_b[] = {5, 6, 7};
	int size_a = 3;
	int size_b = 3;
	push(stack_a, &size_a, stack_b, &size_b);

	int i = 0;
	ft_printf("stack a : \n");
	while (i < size_a)
	{
		ft_printf("%d ", stack_a[i]);
		i++;
	}
	ft_printf("\n");
	ft_printf("size_a: %d", size_a);
	ft_printf("\n");
	ft_printf("stack b : \n");
	i = 0;
	while (i < size_b)
	{
		ft_printf("%d ", stack_b[i]);
		i++;
	}
	ft_printf("\n");
	ft_printf("size_b: %d", size_b);
	ft_printf("\n");
	return (0);
}*/

int	is_sorted(long *stack, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size && stack[i] < stack[j])
			j++;
		if (j < size)
			return (0);
		i++;
	}
	return (1);
}

/*int main(void)
{
	long stack_a[] = {8, 3, 4};
	ft_printf("%d", is_sorted(stack_a, 3));
}*/