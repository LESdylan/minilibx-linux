/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_ext_randr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlesieur <dlesieur@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/08 00:00:00 by dlesieur          #+#    #+#             */
/*   Updated: 2026/03/09 14:58:21 by dlesieur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifdef MLX_USE_XRANDR

# include "mlx_int.h"
# include <X11/extensions/Xrandr.h>

static int	randr_find_output(t_xvar *xvar, XRRScreenResources *res,
		XRROutputInfo **out)
{
	int				i;
	int				idx;
	XRROutputInfo	*info;

	*out = NULL;
	idx = -1;
	i = res->noutput;
	while (i--)
	{
		info = XRRGetOutputInfo(xvar->display, res, res->outputs[i]);
		if (info->connection == RR_Connected)
		{
			*out = info;
			idx = i;
			i = 0;
		}
		else
			XRRFreeOutputInfo(info);
	}
	return (idx);
}

static int	randr_find_mode(XRROutputInfo *o, XRRScreenResources *res,
		XWindowAttributes *watt)
{
	int	i;
	int	j;
	int	best;

	best = -1;
	i = o->nmode;
	while (i--)
	{
		j = res->nmode;
		while (j--)
		{
			if (res->modes[j].id != o->modes[i])
				continue ;
			if (res->modes[j].width < (unsigned int)watt->width)
				continue ;
			if (res->modes[j].height < (unsigned int)watt->height)
				continue ;
			if (best == -1
				|| res->modes[best].width > res->modes[j].width
				|| res->modes[best].height > res->modes[j].height)
				best = i;
		}
	}
	return (best);
}

static void	randr_apply_grab(t_xvar *xvar, t_win_list *win,
		int fullscreen)
{
	XMoveWindow(xvar->display, win->window, 0, 0);
	XMapRaised(xvar->display, win->window);
	if (fullscreen)
	{
		XGrabKeyboard(xvar->display, win->window, False,
			GrabModeAsync, GrabModeAsync, CurrentTime);
	}
	else
	{
		XUngrabPointer(xvar->display, CurrentTime);
		XUngrabKeyboard(xvar->display, CurrentTime);
	}
	XSync(xvar->display, False);
	sleep(1);
}

static int	randr_cleanup(XRRScreenResources *res,
		XRROutputInfo *info, XRRCrtcInfo *crtc)
{
	if (crtc)
		XRRFreeCrtcInfo(crtc);
	if (info)
		XRRFreeOutputInfo(info);
	XRRFreeScreenResources(res);
	return (0);
}

int	mlx_ext_fullscreen(t_xvar *xvar, t_win_list *win, int fullscreen)
{
	XWindowAttributes	watt;
	XRRScreenResources	*res;
	XRROutputInfo		*o_info;
	XRRCrtcInfo			*crtc;
	static RRMode		smode;

	if (!XGetWindowAttributes(xvar->display, win->window, &watt))
		return (0);
	res = XRRGetScreenResources(xvar->display, xvar->root);
	if (randr_find_output(xvar, res, &o_info) < 0 || !o_info)
		return (randr_cleanup(res, NULL, NULL));
	if (!fullscreen && smode == (RRMode) - 1)
		return (randr_cleanup(res, o_info, NULL));
	crtc = XRRGetCrtcInfo(xvar->display, res, o_info->crtc);
	smode = crtc->mode;
	if (fullscreen)
		smode = o_info->modes[randr_find_mode(o_info, res, &watt)];
	XRRSetCrtcConfig(xvar->display, res, o_info->crtc,
		CurrentTime, 0, 0, smode, crtc->rotation,
		&res->outputs[0], 1);
	randr_apply_grab(xvar, win, fullscreen);
	randr_cleanup(res, o_info, crtc);
	return (1);
}

#endif
