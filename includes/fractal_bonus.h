/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractal_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 18:57:20 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/26 20:08:42 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTAL_BONUS_H
# define FRACTAL_BONUS_H

# include "../mlx/mlx.h"
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <math.h>
# include <X11/keysym.h>

# define WIDTH 1200
# define HEIGHT 800
# define ITER_AM 10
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
# define MAX_LENGTH 100.0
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

typedef struct s_fractal
{
	void		*mlx;
	void		*window;
	void		*img;
	char		*img_addr;
	int			endian;
	int			img_length;
	int			bits_per_pixel;
	int			iter;
	int			type;
	t_complex	corner;
	t_ftype		length;
	t_point		*plane;
	t_complex	c;
}	t_fractal;

void	set_colour_fractal(t_fractal *fractal, t_point *point);
void	paint_black_fractal(t_fractal *fractal, t_point *point);
void	comp_sum_assign(t_complex *z1, t_complex z2);
t_ftype	module(t_complex z);
void	square(t_complex *z);
void	fractal(int type, t_complex c);
int		key_fractal_hook(int keycode, t_fractal *fractal);
void	restart_plane_fractal(t_fractal *fractal, t_point *plane);
int		fractal_mouse_hook_event(int key, int x, int y, t_fractal *fractal);
void	start(int ac, int type, char **av);
int		is_not_valid(int ac, char **av);
int		into_mode(int type);
int		free_fractal(t_fractal *fractal);
t_ftype	max(t_ftype a, t_ftype b);
void	move_fractal(t_fractal *fractal, int keycode);
void	display_options(void);

#endif