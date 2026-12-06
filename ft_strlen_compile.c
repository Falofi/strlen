/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_strlen_compile.c                               :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: tomperei <tomperei@student.42lehavre.fr>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/06 15:02:11 by tomperei         #+#    #+#              */
/*   Updated: 2026/12/06 15:02:11 by tomperei        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

/*
 * Le programme ne compile pas, et c'est voulu : la longueur est dans
 * le message d'erreur du compilateur.
 *
 *   cc ft_strlen_compile.c
 *   error: assignment to 'int *' from incompatible pointer type 'char (*)[5]'
 */
#define ft_strlen(s)	((char (*)[sizeof(s) - 1])0)

int	main(void)
{
	int	*reponse;

	reponse = ft_strlen("salut");
	return (0);
}
