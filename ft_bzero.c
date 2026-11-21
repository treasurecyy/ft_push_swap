/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 18:59:47 by ycao              #+#    #+#             */
/*   Updated: 2026/11/04 19:15:41 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	ft_memset(s, 0, n);
}

/*#include <stdio.h>
int main(void)
{
	int test[] = {1,2,3,4,5,6};
	ft_bzero(test, sizeof(int) * 2);
	int i = 0;
	while(i < 6)
		printf("%d", test[i++]);
}*/