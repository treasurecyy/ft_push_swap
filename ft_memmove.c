/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 19:16:04 by ycao              #+#    #+#             */
/*   Updated: 2026/11/04 19:16:04 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t				j;
	unsigned char		*ptr_dest;
	const unsigned char	*ptr_src;

	j = n;
	ptr_dest = (unsigned char *)dest;
	ptr_src = (const unsigned char *)src;
	if (ptr_dest > ptr_src)
	{
		while (j > 0)
		{
			j--;
			ptr_dest[j] = ptr_src[j];
		}
	}
	else
		ft_memcpy(ptr_dest, ptr_src, n);
	return (dest);
}

/*#include <stdio.h>
int main(void)
{
	char	test[] = "bcdef";
	ft_memmove(test, (test + 1), sizeof(char)*4);
	printf("%s", test);
}*/
