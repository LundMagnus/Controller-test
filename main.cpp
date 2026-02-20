#include <SDL2/SDL.h>
#include <iostream>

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
            if (e.type == SDL_JOYBUTTONDOWN) {
                std::cout << "Knap trykket: " << (int)e.jbutton.button << std::endl;
            }
            if (e.type == SDL_JOYAXISMOTION) {
                // Analogpinde (akse 0 og 1 er typisk venstre pind)
                if (abs(e.jaxis.value) > 8000) { // "Deadzone" for at undgå støj
                    std::cout << "Akse " << (int)e.jaxis.axis << " flyttet til " << e.jaxis.value << std::endl;
                }
            }
        }
    }

    SDL_JoystickClose(gGameController);
    SDL_Quit();
    return 0;
}