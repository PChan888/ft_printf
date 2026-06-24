/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kaichan <kaichan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 14:51:30 by kaichan           #+#    #+#             */
/*   Updated: 2025/11/07 23:28:20 by kaichan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
# include <stdint.h>

// Main ft_printf function
int	ft_printf(const char *fmt, ...);
// ft_convert helper functions
int	ft_printchar(char c);
int	ft_printstr(char *s);
int	ft_printnbr(int nb);
int	ft_printunsigned(unsigned int nb);
int	ft_printhex(unsigned long long int n, char fmt);
int	ft_printpointer(uintptr_t p);

#endif
