#include "push_swap.h"

void	bench_str(const char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	write(2, s, len);
}

void	bench_num(long n)
{
	char	c;

	if (n >= 10)
		bench_num(n / 10);
	c = '0' + n % 10;
	write(2, &c, 1);
}

void	bench_disorder(double disorder)
{
	long	scaled;

	scaled = (long)(disorder * 10000 + 0.5);
	bench_num(scaled / 100);
	bench_str(".");
	bench_num(scaled % 100 / 10);
	bench_num(scaled % 10);
}
