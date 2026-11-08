#include "libft.h"

long ft_atoi_l(const char *nptr);
int is_valid(long *stack_a, int argc, char **argv);
void convert_to_num(long *stack_a, int argc, char **argv);
int is_number(int argc, char **argv);
int within_integer(long *stack, int size);
int no_dup(long *stack, int size);

int main(int argc, char **argv)
{
	int *stack_a;
	int *stack_b;

	stack_a = ft_calloc(argc - 1, sizeof(int));
	stack_b = ft_calloc(argc - 1, sizeof(int));
	if (!stack_a || !stack_b)
	{
		free(stack_a);
		free(stack_b);
		return (1);
	}
	if (is_valid(stack_a, argc, argv))
		return (0);
	else
		write(2, "Error\n", 6);
}

int is_valid(long *stack_a, int argc, char **argv)
{
	if (is_number(argc, argv))
	{
		convert_to_num(stack_a, argc, argv);
		if (within_integer(stack_a, argc - 1) && no_dup(stack_a, argc - 1))
			return (1);
		else
			return (0);
	}
	else
		return (0);
}

void convert_to_num(long *stack_a, int argc, char **argv)
{
	int i;
	int j;

	i = 1;
	j = 0;
	while (i < argc)
	{
		stack_a[j] = ft_atoi_l(argv[i]);
		i++;
		j++;
	}
}

int is_number(int argc, char **argv)
{
	int i;
	int j;

	i = 1;
	while (i < argc)
	{
		j = 0;
		if (argv[i][0] == '-' || argv[i][0] == '+')
			j++;
		if (argv[i][j] == '\0')
			return (0);
		while (argv[i][j])
		{
			if (!ft_isdigit(argv[i][j]))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int within_integer(long *stack, int size)
{
	int i;

	i = 0;
	while (i < size)
	{
		if (stack[i] > 2147483647 || stack[i] < -2147483648)
			return (0);
		i++;
	}
	return (1);
}

int no_dup(long *stack, int size)
{
	int i;
	int j;

	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size && stack[j] != stack[i])
			j++;
		if (j != size)
			return (0);
		i++;
	}
	return (1);
}

long ft_atoi_l(const char *nptr)
{
	size_t i;
	long sign = 1;
	long result = 0;

	i = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '-')
		sign = -1;
	if (nptr[i] == '-' || nptr[i] == '+')
		i++;
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		result = result * 10 + nptr[i] - '0';
		i++;
	}
	return (sign * result);
}