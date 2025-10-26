/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractal.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 19:07:56 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 18:26:50 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTAL_H
# define FRACTAL_H

# include "../mlx/mlx.h"
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <math.h>
# include <X11/keysym.h>

# define WIDTH 800
# define HEIGHT 600
# define ITER_AM 50
# define COLOUR_TYPE 2
# define DEPTH_EXP 0.3
# define CUT0FF 0.2
# define SHIFT 0.0
# define BUFFER 1000
# define POWER 0.5
# define PI 3.14159265358979323846
# define LENGTH 3.5
# define RE0 -2.5
# define IM0 1.2
# define ZOOM_OUT 5
# define ZOOM_IN 4
# define ZOOM_RATE 1.3
# define UP 1
# define DOWN 2
# define LEFT 3
# define RIGHT 4
# define MIN_LENGTH 0.0000000000000000000000000000000001
# define MAX_LENGTH 1000000000000000000000000.0
# define MOVE_RATE 0.2

typedef double	t_ftype;

typedef struct s_complex
{
	t_ftype	re;
	t_ftype	im;
}	t_complex;

typedef struct s_point
{
	int			x;
	int			y;
	int			iter;
	t_complex	pos;
	t_complex	current;
	char		state;
}	t_point;

typedef struct mandel
{
	void		*mlx;
	void		*window;
	void		*img;
	char		*img_addr;
	int			endian;
	int			img_length;
	int			bits_per_pixel;
	int			iter;
	t_complex	corner;
	t_ftype		length;
	t_point		*plane;
}	t_mandel;

typedef struct julia
{
	void		*mlx;
	void		*window;
	void		*img;
	char		*img_addr;
	int			endian;
	int			img_length;
	int			bits_per_pixel;
	int			iter;
	t_complex	corner;
	t_ftype		length;
	t_point		*plane;
	t_complex	c;
}	t_julia;

void		display_options(void);
int			is_not_valid(int ac, char **av);
void		start(int ac, char **av);
void		mandelbrot(void);
void		julia(t_complex c);
int			free_mandelbrot(t_mandel *mandel);
int			free_julia(t_julia *julia);
t_complex	comp_sum(t_complex z1, t_complex z2);
void		comp_sum_assign(t_complex *z1, t_complex z2);
t_complex	comp_prod(t_complex z1, t_complex z2);
void		comp_prod_assign(t_complex *z1, t_complex *z2);
t_complex	neg(t_complex z);
void		negate(t_complex *z);
void		square(t_complex *z);
t_ftype		module(t_complex z);
t_complex	zero(void);
void		set_colour_mandelbrot(t_mandel *mandel, t_point *point);
t_ftype		max(t_ftype	a, t_ftype b);
int			key_mandel_hook(int keycode, t_mandel *data);
int			key_julia_hook(int keycode, t_julia *julia);
void		set_colour_julia(t_julia *julia, t_point *point);
void		paint_black_julia(t_julia *julia, t_point *point);
void		paint_black_mandel(t_mandel *mandel, t_point *point);
int			mandel_mouse_hook_event(int key, int x, int y, t_mandel *mandel);
int			julia_mouse_hook_event(int key, int x, int y, t_julia *julia);
t_point		*init_plane_mandel(t_complex corner, t_ftype length);
t_point		init_point_mandel(int i, int j, t_complex corner, t_ftype length);
t_point		*init_plane_julia(t_complex corner, t_ftype length);
t_point		init_point_julia(int i, int j, t_complex corner, t_ftype length);
void		restart_plane_mandel(t_mandel *mandel, t_point *plane);
void		restart_plane_julia(t_julia *julia, t_point *plane);
void		move_mandel(t_mandel *mandel, int keycode);
void		move_julia(t_julia *julia, int keycode);

#endif