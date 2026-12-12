# fract-ol

![Language](https://img.shields.io/badge/language-C-blue)
![Graphics](https://img.shields.io/badge/graphics-MiniLibX-orange)
![School](https://img.shields.io/badge/1337-42%20Network-black)

An interactive fractal explorer written in C with **MiniLibX**, the small X11 graphics library used at 42.

## Fractals

| Fractal | Command |
| --- | --- |
| Mandelbrot | `./fractol mandelbrot <iterations>` |
| Julia (any constant) | `./fractol julia <iterations> <real> <imaginary>` |
| Dendrite (bonus) | `./fractol dendrite <iterations>` |
| Burning Ship (bonus) | `./fractol burning_ship <iterations>` |

Examples:

```bash
./fractol mandelbrot 100
./fractol julia 100 -0.8 0.156
./fractol burning_ship 80
```

## Controls

| Input | Action |
| --- | --- |
| Mouse wheel | zoom in / out at the cursor position |
| Arrow keys | move the view |
| `+` / `p` | more iterations (more detail) |
| `-` / `m` | fewer iterations |
| `Esc` / close window | quit and free all resources |

## Build

Requires MiniLibX for Linux and the X11 development headers:

```bash
sudo apt install libx11-dev libxext-dev
git clone https://github.com/42Paris/minilibx-linux.git
cd minilibx-linux && make && sudo cp libmlx.a /usr/local/lib && sudo cp mlx.h /usr/local/include && cd ..
make
```

## How it works

- Each pixel is mapped onto the complex plane. The program iterates `z = z² + c` (with the variant formula for each fractal) until `|z| > 2` or the iteration limit is reached.
- The colour comes from how many iterations a point takes to escape.
- Each frame is drawn into an off-screen image buffer, then shown in one go to avoid flicker.
- Zooming keeps the point under the cursor fixed by recomputing the view's shift and scale.

## What I learned

- Complex numbers and escape-time fractal algorithms
- Event-driven programming with keyboard, mouse and window hooks
- Writing pixels directly into an image buffer and handling resources in a graphics app
