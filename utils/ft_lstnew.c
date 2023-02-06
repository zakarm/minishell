#include "../minishell.h"

t_list	*ft_lstnew(int content)
{
	t_list *p;

	p = (t_list *)malloc(sizeof(t_list));
	if (!p)
		return (NULL);
	p->content = content;
	p->next = NULL;
	return (p);
}
