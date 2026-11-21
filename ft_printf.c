/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 15:44:07 by ycao              #+#    #+#             */
/*   Updated: 2026/11/12 15:44:07 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		count;

	if (format == NULL)
		return (-1);
	i = 0;
	count = 0;
	va_start(args, format);
	count = print_out(format, i, count, args);
	va_end(args);
	return (count);
}

int	print_after_per(int i, va_list args, const char *format, int count)
{
	if (format[i] == 'c')
		count += ft_putchar(va_arg(args, int));
	else if (format[i] == 's')
		count += ft_putstr(va_arg(args, char *));
	else if (format[i] == 'd' || format[i] == 'i')
		count += ft_putnbr(va_arg(args, int));
	else if (format[i] == 'u')
		count += ft_put_unsigned_int(va_arg(args, unsigned int));
	else if (format[i] == 'x')
		count += ft_puthex_lower(va_arg(args, unsigned int));
	else if (format[i] == 'X')
		count += ft_puthex_upper(va_arg(args, unsigned int));
	else if (format[i] == 'p')
		count += ft_putptr(va_arg(args, void *));
	return (count);
}

int	in_prin_str(char c)
{
	int		i;
	char	*printable;

	printable = "csduxXpi";
	i = 0;
	while (printable[i])
	{
		if (printable[i] == c)
			return (1);
		i++;
	}
	return (0);
}

int	print_out(const char *format, int i, int count, va_list	args)
{
	while (format[i] != '\0')
	{
		if (format[i] != '%')
			count += ft_putchar(format[i]);
		else
		{
			i++;
			if (in_prin_str(format[i]) == 1)
				count = print_after_per(i, args, format, count);
			else if (format[i] == '%')
				count += ft_put_percentage();
			else
				break ;
		}
		i++;
	}
	return (count);
}

/*int main(void)
{
	ft_printf("num of printed char : %d\n", ft_printf("Hello World\n"));
	ft_printf("num of printed char : %d\n", ft_printf("%c\n", 'A'));
	ft_printf("num of printed char : %d\n", ft_printf("%p\n", NULL));
	ft_printf("num of printed char : %d\n", ft_printf("%d\n", -2147483648));
	ft_printf("num of printed char : %d\n", ft_printf("%u\n", 2147483647));
	ft_printf("num of printed char : %d\n", ft_printf("%i\n", 2147483647));
	ft_printf("num of printed char : %d\n", ft_printf("%x\n", 0));
	ft_printf("num of printed char : %d\n", ft_printf("%X\n", 'A'));
	ft_printf("num of printed char : %d\n", ft_printf("%p\n", NULL));
	ft_printf("num of printed char : %d\n", ft_printf("%%\n"));
	//	ft_printf("Hello%\n");
	ft_printf("num of printed char : %d\n",
				printf("%d %s %x\n", 42, "hello", 255));
	printf("the result of printf: \n");
	printf("num of printed char : %d\n", printf("Hello World\n"));
	printf("num of printed char : %d\n", printf("%c\n", 'A'));
	printf("num of printed char : %d\n", printf("%p\n", NULL));
	printf("num of printed char : %d\n", printf("%ld\n", -2147483648));
	printf("num of printed char : %d\n", printf("%u\n", 2147483647));
	printf("num of printed char : %d\n", printf("%i\n", 2147483647));
	printf("num of printed char : %d\n", printf("%x\n", 0));
	printf("num of printed char : %d\n", printf("%p\n", NULL));
	printf("num of printed char : %d\n", printf("%%\n"));
	//	printf("Hello%\n");
	printf("num of printed char : %d\n", printf("%d %s %x\n", 42, "hello", 255));

	return (0);
}*/
/*# include <stdio.h>
int main (void)
{
	printf("num of printed char : %\n", ft_printf("%u\n", 2147483647));
	ft_printf("num of printed char : %\n", ft_printf("%i\n", 2147483647));
}*/