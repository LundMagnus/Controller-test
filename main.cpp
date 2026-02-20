#include <SDL2/SDL.h>
#include <iostream>
#include <cstdio>

#define X_LS 0
#define Y_LS 1
#define LT   2
#define X_LR 3
#define Y_LR 4
#define RT   5
#define A    0
#define B    1
#define Y    2
#define X    3
#define LB   4
#define RB   5
#define MIN  6
#define PLU  7


int main() {
    // 1. Initialiser SDL Joystick systemet
    SDL_Init(SDL_INIT_JOYSTICK);

    // 2. Tjek om der er en controller tilsluttet
    if (SDL_NumJoysticks() < 1) {
        std::cout << "Ingen controller fundet!" << std::endl;
        return 1;
    }

    // 3. Åbn den første tilgængelige controller
    SDL_Joystick* gGameController = SDL_JoystickOpen(0);

    // 4. Input-loop
    SDL_Event e;
    bool quit = false;

    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {

        }
    }

    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_JOYBUTTONDOWN) {
                std::cout << "Knap trykket: " << (int)e.jbutton.button << std::endl;
            }
            if (e.type == SDL_JOYAXISMOTION) {
                // Analogpinde (akse 0 og 1 er typisk venstre pind)
                if (abs(e.jaxis.value) > 1000) { // "Deadzone" for at undgå støj
                    std::cout << "Akse " << (int)e.jaxis.axis << " flyttet til " << e.jaxis.value << std::endl;
                }
            }
        }
    }

    SDL_JoystickClose(gGameController);
    SDL_Quit();
    return 0;
}