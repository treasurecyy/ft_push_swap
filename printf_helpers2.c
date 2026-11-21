/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 16:31:56 by ycao              #+#    #+#             */
/*   Updated: 2026/11/12 16:31:56 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex_lower(unsigned int nb)
{
	int		count;
	char	*hex;

	count = 0;
	hex = "0123456789abcdef";
	if (nb < 16)
	{
		count += write(1, &hex[nb], 1);
	}
	else
	{
		count += ft_puthex_lower(nb / 16);
		count += write(1, &hex[nb % 16], 1);
	}
	return (count);
}

int	ft_puthex_upper(unsigned int nb)
{
	int		count;
	char	*hex;

	count = 0;
	hex = "0123456789ABCDEF";
	if (nb < 16)
	{
		count += write(1, &hex[nb], 1);
	}
	else
	{
		count += ft_puthex_upper(nb / 16);
		count += write(1, &hex[nb % 16], 1);
	}
	return (count);
}

int	ft_puthex_pointer(unsigned long ptr)
{
	int		count;
	char	*hex;

	count = 0;
	hex = "0123456789abcdef";
	if (ptr < 16)
	{
		count += write(1, &hex[ptr], 1);
	}
	else
	{
		count += ft_puthex_pointer(ptr / 16);
		count += write(1, &hex[ptr % 16], 1);
	}
	return (count);
}

int	ft_putptr(void *ptr)
{
	unsigned long	address;
	int				count;

	if (ptr == NULL)
		return (write(1, "(nil)", 5));
	count = 0;
	address = (unsigned long)ptr;
	count += write(1, "0x", 2);
	count += ft_puthex_pointer(address);
	return (count);
}
