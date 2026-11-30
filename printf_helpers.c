/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 15:44:07 by ycao              #+#    #+#             */
/*   Updated: 2026/11/12 15:44:07 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	write(1, &c, 1);
	return (1);
}

int	ft_putstr(char *str)
{
	int	n;

	n = 0;
	if (!str)
	{
		write(1, "(null)", 6);
		return (6);
	}
	while (str[n] != '\0')
	{
		ft_putchar(str[n]);
		n++;
	}
	return (n);
}

int	ft_putnbr(int nb)
{
	long	m;
	char	c;
	int		count;

	m = nb;
	count = 0;
	if (m < 0)
	{
		count += write(1, "-", 1);
		m = -m;
	}
	if (m <= 9)
	{
		c = m + '0';
		count += write(1, &c, 1);
	}
	else
	{
		count += ft_putnbr(m / 10);
		c = m % 10 + '0';
		count += write(1, &c, 1);
	}
	return (count);
}

int	ft_put_unsigned_int(unsigned int nb)
{
	char	c;
	int		count;

	count = 0;
	if (nb <= 9)
	{
		c = nb + '0';
		count += write(1, &c, 1);
	}
	else
	{
		count += ft_put_unsigned_int(nb / 10);
		c = nb % 10 + '0';
		count += write(1, &c, 1);
	}
	return (count);
}

int	ft_put_percentage(void)
{
	write(1, "%", 1);
	return (1);
}

/*int main(void)
{
	char *h;
	char c;
	h = &c;
	ft_putptr(h);
	return (0);
}*/