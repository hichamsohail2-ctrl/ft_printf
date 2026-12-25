/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthexlow.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohail <sohail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 21:30:01 by sohail            #+#    #+#             */
/*   Updated: 2026/12/23 17:47:18 by sohail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

static void	ft_putchar(char c)
{
	write(1, &c, 1);
}

static int	ft_len(unsigned int nb)
{
	int	len;

	len = 0;
	while (nb >= 16)
	{
		nb /= 16;
		len++;
	}
	return (len + 1);
}

static void	ft_putrev(char *s, int i)
{
	while (i >= 0)
	{
		ft_putchar(s[i]);
		i--;
	}
	free(s);
}

int	ft_puthexlow(unsigned int nb)
{
	unsigned int	hex;
	unsigned int	n;
	int				i;
	char			*src;
	char			*dest;

	dest = malloc(ft_len(nb));
	if (!dest)
		return (0);
	src = "0123456789abcdef";
	n = nb;
	hex = 0;
	i = 0;
	while (nb >= 16)
	{
		nb /= 16;
		hex = nb * 16;
		hex = n - hex;
		n = nb;
		dest[i] = src[hex];
		i++;
	}
	dest[i] = src[nb];
	ft_putrev(dest, i);
	return (i + 1);
}
