#include "../minishell.h"

t_list	*ft_lstlast(t_list *lst)
{
	int		i;
	int		s;
	t_list	*ls;

	ls = lst;
	i = 0;
	s = ft_lstsize(ls);
	while (ls)
	{
		if (i == s - 1)
			return (ls);
		ls = ls->next;
		i++;
	}
	return (NULL);
}
