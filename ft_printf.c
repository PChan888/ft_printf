/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kaichan <kaichan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:18:45 by kaichan           #+#    #+#             */
/*   Updated: 2025/11/07 23:41:59 by kaichan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
// #include <stdio.h>
// #include <unistd.h>
// #include <stdlib.h>
// #include <stdarg.h>
// #include <stdint.h>	
// My implementation of ft_printf
// args can also be interperted at arg-pointer (ap)
// what I want to do: 
// I want to implement a simplified version of printf that handles 
// %s, %c, %i, %d, %p, %u, %x, %X, and %% specifiers.
// The main printf function will parse the format string and call helper 
// functions.
// Each helper function will handle a specific specifier and print the
// corresponding argument.
// The function will return the total number of characters printed.
//
// ft_printf: main function
// since the prinft returns the number of characters printed
// initialize a counter to keep track of the number of characters printed
// int len = 0;
// we also have to handle edge cases such as null format string
// if fmt is null, return -1
// we also need to use va_list to handle variable arguments
// va_start to initialize the va_list
// under the hood is: uint *ap;
// ap = (uint*)(void*)&fmt + 1;
// to get to the next line we use va_args
// va_end to clean up the va_list
// (fmt != '\0') and (*fmt) no difference
// modified ft_putchar that returns the number of characters printed
// renamed to ft_printchar to avoid confusion with standard ft_putchar

int	ft_printchar(char c)
{
	return (write(1, &c, 1));
}

int	ft_convert(const char *fmt, va_list args)
{
	int	len;

	len = 0;
	if (*fmt == '\0')
		return (0);
	if (*fmt == 'c')
		len += ft_printchar(va_arg(args, int));
	else if (*fmt == 's')
		len += ft_printstr(va_arg(args, char *));
	else if (*fmt == 'd' || *fmt == 'i')
		len += ft_printnbr(va_arg(args, int));
	else if (*fmt == 'p')
		len += ft_printpointer((uintptr_t)va_arg(args, void *));
	else if (*fmt == 'u')
		len += ft_printunsigned(va_arg(args, unsigned int));
	else if (*fmt == 'x' || *fmt == 'X')
		len += ft_printhex(va_arg(args, unsigned int), *fmt);
	else if (*fmt == '%')
		len += ft_printchar('%');
	return (len);
}

int	ft_printf(const char *fmt, ...)
{
	va_list	args;
	int		len;

	if (!fmt)
		return (-1);
	va_start(args, fmt);
	len = 0;
	while (*fmt != '\0')
	{
		if (*fmt == '%')
		{
			fmt++;
			len += ft_convert(fmt, args);
		}
		else
			len = len + write(1, fmt, 1);
		fmt++;
	}
	va_end(args);
	return (len);
}

// int main()
// {
// 	int count;
// 	count = ft_printf("Hello, %s!\n", "Alice");
// 	ft_printf("Printed characters. %d\n", count);
// 	return (0);
// }
