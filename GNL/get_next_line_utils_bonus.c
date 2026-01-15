/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dporhomo <dporhomo@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 11:11:16 by dporhomo          #+#    #+#             */
/*   Updated: 2025/12/18 10:52:10 by dporhomo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

char	*ft_strchr(const char *s, int c)
{
	char	*ps;
	char	c_find;

	if (!s)
		return (NULL);
	ps = (char *)s;
	c_find = (char)c;
	while (*ps)
	{
		if (*ps == c_find)
			return (ps);
		ps++;
	}
	if (c == '\0')
		return (ps);
	return (NULL);
}

char	*ft_strjoin(char *st, char const *bu)
{
	char	*joined;
	size_t	i;
	size_t	j;

	i = 0;
	if (st)
		i = ft_strlen(st);
	joined = (char *)malloc(sizeof(char) * (i + ft_strlen(bu) + 1));
	if (!joined)
	{
		free(st);
		return (NULL);
	}
	i = 0;
	while (st && st[i])
	{
		joined[i] = st[i];
		i++;
	}
	j = 0;
	while (bu[j])
		joined[i++] = bu[j++];
	joined[i] = '\0';
	free(st);
	return (joined);
}

t_list	*ft_get_node(t_list **head, int fd)
{
	t_list	*node;

	node = *head;
	while (node)
	{
		if (node->fd == fd)
			return (node);
		node = node->next;
	}
	node = (t_list *)malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	node->fd = fd;
	node->stash = NULL;
	node->next = *head;
	*head = node;
	return (node);
}

void	ft_remove_node(t_list **head, int fd)
{
	t_list	*curr;
	t_list	*prev;

	curr = *head;
	prev = NULL;
	while (curr)
	{
		if (curr->fd == fd)
		{
			if (prev)
				prev->next = curr->next;
			else
				*head = curr->next;
			if (curr->stash)
				free(curr->stash);
			free(curr);
			return ;
		}
		prev = curr;
		curr = curr->next;
	}
}
