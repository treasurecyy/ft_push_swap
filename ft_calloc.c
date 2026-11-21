/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ycao <ycao@learner.42.tech>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 18:59:53 by ycao              #+#    #+#             */
/*   Updated: 2026/11/04 19:18:27 by ycao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void *ft_calloc(size_t nmemb, size_t size)
{
	void *ptr;

	if (size != 0 && nmemb > ~(size_t)0 / size)
		return (NULL);
	if (nmemb == 0 || size == 0)
	{
		ptr = malloc(1);
		if (ptr == NULL)
			return (NULL);
		*(char *)ptr = '\0';
		return (ptr);
	}
	ptr = malloc(size * nmemb);
	if (ptr == NULL)
		return (NULL);
	ft_bzero(ptr, size * nmemb);
	return (ptr);
}

/*#include <stdio.h>
#include <stdint.h>
int main(void)
{
	size_t nmemb = SIZE_MAX;
	size_t size = SIZE_MAX;
//	int *arr = (int *)ft_calloc(nmemb, size);

	int *arr_calloc = ft_calloc(nmemb, size);
	if (arr_calloc == NULL)
	{
		printf("Memory allocation failed\n");
		return 1;
	}
	printf("result of ft_calloc: \n");
//	while(nmemb--)
//	{
//		printf("%d ", arr[nmemb]);
//	}
//	printf("result of calloc: \n");
	while(nmemb--)
	{
		printf("%d ", arr_calloc [nmemb]);
	}
	printf("SIZE_MAX = %zu\n", SIZE_MAX);
	free(arr_calloc);
	return 0;
}*/