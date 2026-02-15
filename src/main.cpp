#include <SDL2/SDL.h>
#include <iostream>
#include <cmath>
#include <algorithm>

const int WIDTH = 800;
const int HEIGHT = 600;

float angle = 0.0f;

// ===================== PUT PIXEL =====================
void PutPixel(SDL_Renderer* renderer, int x, int y, SDL_Color color)
{
    int screenX = WIDTH/2 + x;
    int screenY = HEIGHT/2 - y;

    if (screenX < 0 || screenX >= WIDTH || screenY < 0 || screenY >= HEIGHT)
        return;

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
    SDL_RenderDrawPoint(renderer, screenX, screenY);
}

// ===================== DDA =====================
void LineDDA(SDL_Renderer* renderer, int x0, int y0, int x1, int y1, SDL_Color color)
{
    int dx = x1 - x0;
    int dy = y1 - y0;

    int steps = std::max(abs(dx), abs(dy));
    if (steps == 0) return;

    float xIncrement = dx / (float)steps;
    float yIncrement = dy / (float)steps;

    float x = x0;
    float y = y0;

    for (int i = 0; i <= steps; i++)
    {
        PutPixel(renderer, round(x), round(y), color);
        x += xIncrement;
        y += yIncrement;
    }
}

// ===================== BRESENHAM GENERAL =====================
void LineBresenham(SDL_Renderer* renderer, int x0, int y0, int x1, int y1, SDL_Color color)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int err = dx - dy;

    while (true)
    {
        PutPixel(renderer, x0, y0, color);

        if (x0 == x1 && y0 == y1)
            break;

        int e2 = 2 * err;

        if (e2 > -dy)
        {
            err -= dy;
            x0 += sx;
        }

        if (e2 < dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

// ===================== MAIN =====================
int main(int argc, char* argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "Error SDL\n";
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow("Semana 05 - Motor Pixel",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT,
        SDL_WINDOW_SHOWN);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);

    bool running = true;
    SDL_Event e;

    while (running)
    {
        Uint32 start = SDL_GetTicks(); // medir tiempo frame

        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = false;

            if (e.type == SDL_KEYDOWN)
            {
                if (e.key.keysym.sym == SDLK_ESCAPE)
                    running = false;

                if (e.key.keysym.sym == SDLK_LEFT)
                    angle -= 5;

                if (e.key.keysym.sym == SDLK_RIGHT)
                    angle += 5;
            }
        }

        // ================= LIMPIAR =================
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_Color white = {255,255,255};
        SDL_Color red   = {255,0,0};
        SDL_Color gray  = {50,50,50};
        SDL_Color green = {0,255,0};

        // ================= MINI APP 1: REJILLA =================
        for (int i = -WIDTH/2; i <= WIDTH/2; i += 40)
            LineDDA(renderer, i, -HEIGHT/2, i, HEIGHT/2, gray);

        for (int j = -HEIGHT/2; j <= HEIGHT/2; j += 40)
            LineDDA(renderer, -WIDTH/2, j, WIDTH/2, j, gray);

        // Ejes principales
        LineBresenham(renderer, -WIDTH/2, 0, WIDTH/2, 0, green);
        LineBresenham(renderer, 0, -HEIGHT/2, 0, HEIGHT/2, green);

        // ================= MINI APP 2: LÍNEA ROTATORIA =================
        float rad = angle * 3.14159265f / 180.0f;
        int x = 250 * cos(rad);
        int y = 250 * sin(rad);

        LineBresenham(renderer, 0, 0, x, y, white);

        // ================= COMPARACIÓN DDA =================
        LineDDA(renderer, -300, -100, 200, 150, red);

        SDL_RenderPresent(renderer);

        Uint32 end = SDL_GetTicks();
        std::cout << "Tiempo frame: " << end - start << " ms\n";
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
