#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>

#define ITER 44
#define CONVERGENCE_RADIUS 64
#define XMIN -2
#define XMAX 1
#define YMIN -1.25
#define YMAX 1.25
#define SCALE 3500
#define XRES (int)(SCALE * (XMAX - XMIN))
#define YRES (int)(SCALE * (YMAX - YMIN))

typedef struct {
    long double x;
    long double y;
} Cord;
typedef struct {
    long double x1;
    long double x2;
    long double y1;
    long double y2;
} Rect;

void draw(Rect *domain, SDL_Renderer *ren) {
    int color[4];
    Cord zn;
    Cord zn_old;
    Cord pixel;
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);
    for (int i = 0; i < XRES; i++) {
        for (int j = 0; j < YRES; j++) {
            int k = 0;
            pixel.x = (domain->x2 - domain->x1) * (i / (long double)XRES) + domain->x1;
            pixel.y = (domain->y2 - domain->y1) * (j / (long double)YRES) + domain->y1;
            zn_old.x = 0;
            zn_old.y = 0;
            while (k < ITER && zn_old.x * zn_old.x + zn_old.y * zn_old.y < CONVERGENCE_RADIUS * CONVERGENCE_RADIUS) {
                zn.x = (zn_old.x + zn_old.y) * (zn_old.x - zn_old.y) + pixel.x;
                zn.y = 2 * zn_old.x * zn_old.y + pixel.y;
                zn_old.x = zn.x;
                zn_old.y = zn.y;
                k++;
            }
            if (k == ITER) {
                color[0] = 0;
                color[1] = 0;
                color[2] = 0;
                color[3] = 255;
            } else {
                double log_zn = log(zn.x * zn.x + zn.y * zn.y) / 2.0;
                double nu = k - log(log_zn / log(CONVERGENCE_RADIUS)) / log(2);
                double t = nu / (double)ITER;
                // ====== lerp
                // color[0] = (int)round(t * 255);
                // color[1] = (int)round(t * 255);
                // color[2] = (int)round(t * 175) + 80;
                // color[3] = 255;

                // ====== log
                // color[0] = (int)round(255 * log(t * (M_E - 1) + 1));
                // color[1] = (int)round(255 * log(t * (M_E - 1) + 1));
                // color[2] = (int)round(175 * log(t * (M_E - 1) + 1)) + 80;
                // color[3] = 255;

                // ===== pow
                color[0] = (int)(255.0 * pow(t, 2.3));
                color[1] = (int)(255.0 * pow(t, 1.1));
                color[2] = (int)(45.0 + 210.0 * t);
                color[3] = 255;
            }
            SDL_SetRenderDrawColor(ren, color[0], color[1], color[2], color[3]);
            SDL_RenderDrawPoint(ren, i, j);
        }
    }
}

int main() {

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *win = SDL_CreateWindow("Mandelbrot fractal", SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED, XRES, YRES,
                                       SDL_WINDOW_HIDDEN );

    if (!win) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    if (!ren) {
        SDL_DestroyWindow(win);
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    Rect domain = {.x1 = XMIN, .y2 = YMAX, .x2 = XMAX, .y1 = YMIN};
    SDL_Surface *surface = SDL_CreateRGBSurfaceWithFormat(0, XRES, YRES, 32, SDL_PIXELFORMAT_RGBA8888);

    draw(&domain, ren);

    if (SDL_RenderReadPixels(ren, NULL, SDL_PIXELFORMAT_RGBA8888, surface->pixels, surface->pitch)){
        printf("SDL_RenderReadPixels Error: %s\n", SDL_GetError());
    } else {
        if (SDL_SaveBMP(surface, "mandelbrot.bmp")) {
            printf("SDL_SaveBMP Error: %s\n", SDL_GetError());
        }
    }

    SDL_FreeSurface(surface);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();

    return 0;
}
