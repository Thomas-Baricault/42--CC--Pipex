/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free_tab.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:31:21 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:31:22 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_utils.h"

void	ft_free_tab(char **tab)
{
	char	**ptr;

	ptr = tab;
	while (*ptr)
		free(*ptr++);
	free(tab);
	return ;
}
