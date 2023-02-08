/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_astnew_com.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 18:06:04 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/08 18:16:23 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_ast_node  *ft_astnew_com(char *key, char *value)
{
    t_ast_node *ast;

    ast = (t_ast_node *)malloc(sizeof(t_ast_node));
    if (!ast)
        return (NULL);
    ast->key = key;
    ast->value = value;
    ast->right = NULL;
    ast->left = NULL;
    return (ast);
}
