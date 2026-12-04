#include "push_swap.h"

int	*op_counts(void)
{
	static int	counts[OP_COUNT];

	return (counts);
}

void	count_op(t_op op)
{
	op_counts()[op] += 1;
}

int	total_ops(void)
{
	int	i;
	int	total;

	i = 0;
	total = 0;
	while (i < OP_COUNT)
	{
		total += op_counts()[i];
		i++;
	}
	return (total);
}
