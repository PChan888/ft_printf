/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kaichan <kaichan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 19:21:09 by kaichan           #+#    #+#             */
/*   Updated: 2025/11/07 23:53:33 by kaichan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
// #include <unistd.h>
// #include <stdlib.h>
// #include <stdarg.h>
// #include <stdint.h>
// modified ft_putstr that returns the number of characters printed
// renamed to ft_printstr to avoid confusion with standard ft_putstr
// handle null string case
// if s is null, print (null) and return 6
// we iterate with s instead of indexing
// because s is a pointer to a char
// same can be done with indexing but less compact and not conventional in C

int	ft_printstr(char *s)
{
	int	len;

	len = 0;
	if (s == NULL)
		return (write(1, "(null)", 6));
	while (*s)
	{
		len += ft_printchar(*s);
		s++;
	}
	return (len);
}

// modified ft_putnbr that returns the number of characters printed
// renamed to ft_printnbr to avoid confusion with standard ft_putnbr
// handle negative numbers
// use long to handle INT_MIN case
// convert number to string in reverse order and then print
// store digits in a buffer and then print in reverse order
// to avoid recursion and multiple writes
// buffer size of 12 to accommodate INT_MIN and null terminator
// INT_MIN is -2147483648 which has 11 characters including the minus sign
// so buffer size of 12 is sufficient
int	ft_printnbr(int nb)
{
	int		len;
	int		i;
	long	n;
	char	buf[12];

	len = 0;
	i = 0;
	n = nb;
	if (n == 0)
		return (len += write (1, "0", 1));
	if (n < 0)
	{
		len += write (1, "-", 1);
		n = -n;
	}
	while (n > 0)
	{
		buf[i++] = (n % 10) + '0';
		n /= 10;
	}
	while (--i >= 0)
		len += write (1, &buf[i], 1);
	return (len);
}

// modified ft_putunsigned that returns the number of characters printed
// renamed to ft_printunsigned to avoid confusion with standard ft_putunsigned
// similar to ft_printnbr but without handling negative numbers
// use unsigned long to handle large values
// convert number to string in reverse order and then print
// only difference here is removing '-' handling & turning (long) 
// into (unsigned long)

int	ft_printunsigned(unsigned int nb)
{
	int				len;
	int				i;
	unsigned long	n;
	char			buf[12];

	len = 0;
	i = 0;
	n = nb;
	if (n == 0)
		return (len += write (1, "0", 1));
	while (n > 0)
	{
		buf[i++] = (n % 10) + '0';
		n /= 10;
	}
	while (--i >= 0)
		len += write (1, &buf[i], 1);
	return (len);
}

// I did unsigned long long in anticipation of pointer printing
// modified ft_puthex that returns the number of characters printed
// renamed to ft_printhex to avoid confusion with standard ft_puthex
// handle both lowercase and uppercase hex based on fmt
// used interative approach faster than recursion and less stack usage
// convert number to string in reverse order and then print
// approach more specified fmt to 'x' or 'X' handling
int	ft_printhex(unsigned long long int n, char fmt)
{
	int			len;
	int			i;
	char		buf[17];
	const char	*hex_set;

	if (n == 0)
		return (write (1, "0", 1));
	if (fmt == 'x')
		hex_set = "0123456789abcdef";
	else
		hex_set = "0123456789ABCDEF";
	i = 0;
	while (n > 0)
	{
		buf[i++] = hex_set[n % 16];
		n /= 16;
	}
	len = 0;
	while (--i >= 0)
		len += write (1, &buf[i], 1);
	return (len);
}

// modified ft_putpointer that returns the number of characters printed
// renamed to ft_printpointer to avoid confusion with standard ft_putpointer
// uintptr_t for portability across different architectures 32 and 64 bit
// print (nil) for null pointer
// print 0x prefix followed by hex representation of pointer
// reuse ft_printhex for hex printing
// return string length.
int	ft_printpointer(uintptr_t p)
{
	int	len;

	len = 0;
	if (p == 0)
		return (write(1, "(nil)", 5));
	len += write(1, "0x", 2);
	len += ft_printhex(p, 'x');
	return (len);
}