#include "push_swap.h"
#include <limits.h>

static int	read_sign(const char *s, int *sign)
{
	*sign = 1;
	if (s[0] == '-')
		*sign = -1;
	if (s[0] == '-' || s[0] == '+')
		return (1);
	return (0);
}

static int	str_to_int(const char *s, long *out)
{
	long	result;
	int		sign;
	int		i;

	i = read_sign(s, &sign);
	if (!s[i])
		return (0);
	result = 0;
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (0);
		result = result * 10 + (s[i] - '0');
		if (result * sign > INT_MAX || result * sign < INT_MIN)
			return (0);
		i++;
	}
	*out = result * sign;
	return (1);
}

static int	no_dup(long *stack, int size)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			if (stack[i] == stack[j])
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	parse_numbers(long *stack, int count, char **args)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (!str_to_int(args[i], &stack[i]))
			return (0);
		i++;
	}
	return (no_dup(stack, count));
}
