/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nuciftci <nuciftci@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 14:04:06 by nuciftci          #+#    #+#             */
/*   Updated: 2025/04/26 14:04:06 by nuciftci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *str, const char *c, size_t len)
{
	size_t	n;

	if (*c == 0)
		return ((char *)str);
	n = ft_strlen(c);
	while (*str && n <= len)
	{
		if (*str == *c && ft_strncmp(str, c, n) == 0)
			return ((char *)str);
		++str;
		--len;
	}
	return (NULL);
}
