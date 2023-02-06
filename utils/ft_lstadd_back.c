#include "../minishell.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*ls;

	if (lst)
	{
		if (*lst == NULL)
			*lst = new;
		else
		{
			ls = ft_lstlast(*lst);
			ls->next = new;
		}
	}
}
