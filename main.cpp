#include <SDL2/SDL.h>
#include <iostream>
#include "chip8.h"

int main(int argc, char* argv[]) {
    Chip8 chip8;
    if (argc == 1){
        std::cout << "No file name passed in!" << std::endl;
        system("pause");
        return 0;
    }
    if (!chip8.loadROM(argv[1])) {
        std::cout << "Could not load ROM file." << std::endl;
        return 1;
    }
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "CHIP-8 Emulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        640, 320,
        SDL_WINDOW_SHOWN | SDL_WINDOW_INPUT_FOCUS
    );
    SDL_SetWindowInputFocus(window);

    if (!window) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    bool running = true;
    SDL_Event event;

    while (running) {
        uint32_t frameStart = SDL_GetTicks();
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_1: chip8.keypad[0x1] = true; break;
                    case SDLK_2: chip8.keypad[0x2] = true; break;
                    case SDLK_3: chip8.keypad[0x3] = true; break;
                    case SDLK_4: chip8.keypad[0xC] = true; break;
                    case SDLK_q: chip8.keypad[0x4] = true; break;
                    case SDLK_w: chip8.keypad[0x5] = true; break;
                    case SDLK_e: chip8.keypad[0x6] = true; break;
                    case SDLK_r: chip8.keypad[0xD] = true; break;
                    case SDLK_a: chip8.keypad[0x7] = true; break;
                    case SDLK_s: chip8.keypad[0x8] = true; break;
                    case SDLK_d: chip8.keypad[0x9] = true; break;
                    case SDLK_f: chip8.keypad[0xE] = true; break;
                    case SDLK_z: chip8.keypad[0xA] = true; break;
                    case SDLK_x: chip8.keypad[0x0] = true; break;
                    case SDLK_c: chip8.keypad[0xB] = true; break;
                    case SDLK_v: chip8.keypad[0xF] = true; break;
                }
            }
            else if (event.type == SDL_KEYUP) {
                switch (event.key.keysym.sym) {
                    case SDLK_1: chip8.keypad[0x1] = false; break;
                    case SDLK_2: chip8.keypad[0x2] = false; break;
                    case SDLK_3: chip8.keypad[0x3] = false; break;
                    case SDLK_4: chip8.keypad[0xC] = false; break;
                    case SDLK_q: chip8.keypad[0x4] = false; break;
                    case SDLK_w: chip8.keypad[0x5] = false; break;
                    case SDLK_e: chip8.keypad[0x6] = false; break;
                    case SDLK_r: chip8.keypad[0xD] = false; break;
                    case SDLK_a: chip8.keypad[0x7] = false; break;
                    case SDLK_s: chip8.keypad[0x8] = false; break;
                    case SDLK_d: chip8.keypad[0x9] = false; break;
                    case SDLK_f: chip8.keypad[0xE] = false; break;
                    case SDLK_z: chip8.keypad[0xA] = false; break;
                    case SDLK_x: chip8.keypad[0x0] = false; break;
                    case SDLK_c: chip8.keypad[0xB] = false; break;
                    case SDLK_v: chip8.keypad[0xF] = false; break;
                }
            }
        }
        for (int i = 0; i < 12; i++){
            chip8.cycle();
        }
        if (chip8.delay_timer > 0){
            chip8.delay_timer--;
        }
        if (chip8.sound_timer > 0){
            chip8.sound_timer--;
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        for (int col = 0; col < 64; col++){
            for (int row = 0; row < 32; row++){
                if (chip8.display[col][row]){
                    SDL_Rect pixel;
                    pixel.x = col * 10;
                    pixel.y = row * 10;
                    pixel.w = 10;
                    pixel.h = 10;
                    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }
        SDL_RenderPresent(renderer);
        uint32_t frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < 16) {
            SDL_Delay(16 - frameTime);
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}