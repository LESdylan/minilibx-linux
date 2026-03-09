/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_events.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlesieur <dlesieur@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/08 00:00:00 by dlesieur          #+#    #+#             */
/*   Updated: 2026/03/08 17:44:37 by dlesieur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx_ext_int.h"

#define MAX_WIN_HOOKS 16

static void				*g_hook_wins[MAX_WIN_HOOKS];
static t_mlx_ext_hooks	g_hooks[MAX_WIN_HOOKS];

static t_mlx_ext_hooks	*find_hooks(void *win)
{
	int	i;

	i = 0;
	while (i < MAX_WIN_HOOKS)
	{
		if (g_hook_wins[i] == win)
			return (&g_hooks[i]);
		i++;
	}
	return (NULL);
}

static t_mlx_ext_hooks	*alloc_hooks(void *win)
{
	int	i;

	i = 0;
	while (i < MAX_WIN_HOOKS)
	{
		if (!g_hook_wins[i])
		{
			g_hook_wins[i] = win;
			memset(&g_hooks[i], 0, sizeof(t_mlx_ext_hooks));
			return (&g_hooks[i]);
		}
		i++;
	}
	return (NULL);
}

t_mlx_ext_hooks	*mlx_ext_get_hooks(void *win)
{
	t_mlx_ext_hooks	*h;

	h = find_hooks(win);
	if (h)
		return (h);
	return (alloc_hooks(win));
}

void	mlx_on_key(void *win, t_mlx_keyfn fn, void *param)
{
	t_mlx_ext_hooks	*h;

	h = mlx_ext_get_hooks(win);
	if (!h)
		return ;
	h->key_fn = fn;
	h->key_param = param;
	mlx_hook(win, X_KEY_PRESS, X_KEY_PRESS_MASK,
		mlx_ext_key_dispatch, h);
	mlx_hook(win, X_KEY_RELEASE, X_KEY_RELEASE_MASK,
		mlx_ext_keyrel_dispatch, h);
}

void	mlx_on_close(void *win, t_mlx_closefn fn, void *p)
{
	t_mlx_ext_hooks	*h;

	h = mlx_ext_get_hooks(win);
	if (!h)
		return ;
	h->close_fn = fn;
	h->close_param = p;
	mlx_hook(win, X_DESTROY_NOTIFY, X_STRUCTURE_MASK,
		mlx_ext_close_dispatch, h);
}
