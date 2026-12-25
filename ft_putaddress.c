/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putaddress.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sohail <sohail@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 15:40:32 by sohail            #+#    #+#             */
/*   Updated: 2026/12/23 17:46:44 by sohail           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>

static void	ft_putchar(char c)
{
	write(1, &c, 1);
}

static int	ft_len(unsigned long long nb)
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

static int	ft_putrev(char *s, int i)
{
	int	len;

	len = i;
	while (i >= 0)
	{
		ft_putchar(s[i]);
		i--;
	}
	free(s);
	return (len);
}

static int	ft_puthex(unsigned long long nb)
{
	int					i;
	unsigned long long	n;
	unsigned long long	hex;
	char				*s;
	char				*d;

	d = malloc(ft_len(nb));
	if (!d)
		return (0);
	s = "0123456789abcdef";
	i = 0;
	hex = 0;
	n = nb;
	while (nb >= 16)
	{
		nb /= 16;
		hex = nb * 16;
		hex = n - hex;
		n = nb;
		d[i] = s[hex];
		i++;
	}
	d[i] = s[nb];
	return (ft_putrev(d, i) + 1);
}

int	ft_putaddr(void *addr)
{
	unsigned long long	nb;

	if (!addr)
	{
		write(1, "(nil)", 5);
		return (5);
	}
	nb = (unsigned long long)addr;
	write(1, "0x", 2);
	return (ft_puthex(nb) + 2);
}
