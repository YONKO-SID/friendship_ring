#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_render.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_SIZE 800
#define CIRCLE_RADIUS 200
#define DOT_RADIUS 10
#define DOT_COUNT 20

int main(int argc, char* argv[]) {
    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    // Create window
    SDL_Window* window = SDL_CreateWindow("Friendship Ring",
                                        WINDOW_SIZE, WINDOW_SIZE,
                                        0
                                        );
    if (!window) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    float angle = 0.0f;
    const float rotationSpeed = 0.02f;

    // Main game loop
    while (running) {
        SDL_Event event;
        SDL_Delay(16);
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE) {
                    running = false;
                }
            }
        }

        // Clear screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw friendship ring
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        int centerX = WINDOW_SIZE / 2;
        int centerY = WINDOW_SIZE / 2;

        // Draw connecting lines between dots
        for (int i = 0; i < DOT_COUNT; i++) {
            float angle1 = angle + (2 * M_PI * i) / DOT_COUNT;
            float angle2 = angle + (2 * M_PI * (i + 1)) / DOT_COUNT;

            int x1 = centerX + (int)(CIRCLE_RADIUS * cos(angle1));
            int y1 = centerY + (int)(CIRCLE_RADIUS * sin(angle1));
            int x2 = centerX + (int)(CIRCLE_RADIUS * cos(angle2));
            int y2 = centerY + (int)(CIRCLE_RADIUS * sin(angle2));

            // Draw line with a color that changes over time
            Uint8 r = (Uint8)((sin(angle1 * 2) * 0.5 + 0.5) * 255);
            Uint8 g = (Uint8)((sin(angle1 * 2 + 2.094) * 0.5 + 0.5) * 255);
            Uint8 b = (Uint8)((sin(angle1 * 2 + 4.188) * 0.5 + 0.5) * 255);
            SDL_SetRenderDrawColor(renderer, r, g, b, 255);
            SDL_RenderLine(renderer, x1, y1, x2, y2);
        }

        // Draw dots
        for (int i = 0; i < DOT_COUNT; i++) {
            float dotAngle = angle + (2 * M_PI * i) / DOT_COUNT;
            int x = centerX + (int)(CIRCLE_RADIUS * cos(dotAngle));
            int y = centerY + (int)(CIRCLE_RADIUS * sin(dotAngle));

            // Draw filled circle
            for (int w = -DOT_RADIUS; w <= DOT_RADIUS; w++) {
                for (int h = -DOT_RADIUS; h <= DOT_RADIUS; h++) {
                    if (w*w + h*h <= DOT_RADIUS*DOT_RADIUS) {
                        SDL_RenderPoint(renderer, x + w, y + h);
                    }
                }
            }
        }
        SDL_SetRenderScale(renderer, 2.0f, 2.0f);
        SDL_RenderDebugText(renderer, WINDOW_SIZE/5.890f, 18.0f, "Friendship Ring");
        SDL_SetRenderScale(renderer, 1.0f, 1.0f);
        // Update the screen
        SDL_RenderPresent(renderer);

        // Update angle for rotation
        angle += rotationSpeed;
        if (angle > 2 * M_PI) {
            angle -= 2 * M_PI;
        }
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
