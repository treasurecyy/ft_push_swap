/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 17:03:33 by ycao              #+#    #+#             */
/*   Updated: 2026/11/12 17:03:33 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdarg.h>
# include <stddef.h>

int	ft_putchar(char c);

int	ft_putstr(char *str);

int	ft_putnbr(int nb);

int	ft_put_unsigned_int(unsigned int nb);

int	ft_put_percentage(void);

int	ft_puthex_lower(unsigned int nb);

int	ft_puthex_upper(unsigned int nb);

int	ft_puthex_pointer(unsigned long ptr);

int	ft_putptr(void *ptr);

int	ft_printf(const char *format, ...);

int	print_after_per(int i, va_list args, const char *format, int count);

int	in_prin_str(char c);

int	print_out(const char *format, int i, int count, va_list	args);

#endif
