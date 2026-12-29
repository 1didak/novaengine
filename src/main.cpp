#include <iostream>
#include <SDL3/SDL.h>
#include <stdexcept>
#include <string>

class Ventana {
public:
    Ventana(const std::string& titulo, int ancho, int alto) {
      
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            throw std::runtime_error(SDL_GetError());
        }

       

        
        ventana_ = SDL_CreateWindow(titulo.c_str(), ancho, alto, 0);

        if (ventana_ == nullptr){
            std::string error = SDL_GetError();
            SDL_Quit();
            throw std::runtime_error(SDL_GetError());
        }

    }

    ~Ventana() {
      
   
        if (ventana_ != nullptr) {
            SDL_DestroyWindow(ventana_);
        }


      
        SDL_Quit();

    }

    
    Ventana(const Ventana&) = delete;
    Ventana& operator=(const Ventana&) = delete;

private:
    SDL_Window* ventana_ = nullptr;
};

int main() {
    try {
        Ventana ventana("NovaEngine", 800, 600);
        bool ejecutando = true;

        while (ejecutando) {
            SDL_Event evento;

            // TODO 5: mientras haya eventos pendientes, procésalos con SDL_PollEvent(&evento).
            //         Si evento.type es SDL_EVENT_QUIT, pon ejecutando a false.

            while (SDL_PollEvent(&evento)) {
                if (evento.type == SDL_EVENT_QUIT) {
                    ejecutando = false;
                }
            }


        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}