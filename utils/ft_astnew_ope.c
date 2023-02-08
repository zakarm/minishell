/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_astnew_ope.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zmrabet <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/08 18:12:58 by zmrabet           #+#    #+#             */
/*   Updated: 2023/02/08 18:16:27 by zmrabet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_ast_node  *ft_astnew_ope(char *key, char *value, t_ast_node *right, t_ast_node *left)
{
    t_ast_node *ast;
    
    ast = (t_ast_node *)malloc(sizeof(t_ast_node));
    if (!ast)
        return (NULL);
    ast->key=key;
    ast->value=value=value;
    ast->left=left;
    ast->right=right;
    return (ast);
}
