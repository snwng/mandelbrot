# Mandelbrot Fractal Renderer

A minimal Mandelbrot fractal renderer written in C using **SDL2**.

![Mandelbrot Fractal](assets/Mandelbrot.png)

## Requirements

- A C compiler (`gcc` or `clang`)
- **SDL2** library

## Usage

Compile the program:
```bash
gcc main.c -o mandelbrot -lSDL2 -lm
```

Run the program:
```bash
./mandelbrot
```

## Resources

3b1b's video on the Mandelbrot set (This video is what inspired this project): https://www.youtube.com/watch?v=LqbZpur38nw

The Wikipedia page on the Mandelbrot set: https://en.wikipedia.org/wiki/Mandelbrot_set

This blog on the smooth coloring of the Mandelbrot set: https://blogen.pasithee.fr/2019/01/06/smooth-coloring-of-mandelbrot

The SDL2 documentation: https://wiki.libsdl.org/SDL2/FrontPage
