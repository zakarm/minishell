#include "../minishell.h"

int	ft_lstsize(t_list *lst)
{
	t_list	*ls;
	int		i;

	i = 0;
	ls = lst;
	while (ls)
	{
		ls = ls->next;
		i++;
	}
	return (i);
}
