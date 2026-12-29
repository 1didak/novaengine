#include <iostream>
#include <SDL3/SDL.h>
#include <stdexcept>
#include <string>

class Ventana {
public:
    Ventana(const std::string& titulo, int ancho, int alto) {
        // TODO 1: llama a SDL_Init(SDL_INIT_VIDEO).
        //         Si devuelve false, lanza std::runtime_error con SDL_GetError().

        if (!SDL_Init(SDL_INIT_VIDEO)) {
            throw std::runtime_error(SDL_GetError());
        }

        // TODO 2: llama a SDL_CreateWindow(titulo.c_str(), ancho, alto, 0)
        //         y guarda el resultado en ventana_.
        //         Si es nullptr, lanza std::runtime_error con SDL_GetError().

        
        ventana_ = SDL_CreateWindow(titulo.c_str(), ancho, alto, 0);

        if (ventana_ == nullptr){
            throw std::runtime_error(SDL_GetError());
        }

    }

    ~Ventana() {
        // TODO 3: si ventana_ no es nullptr, llama a SDL_DestroyWindow(ventana_).
        
        SDL_DestroyWindow(ventana_);


        // TODO 4: llama a SDL_Quit().
        SDL_Quit();

    }

    // Prohibimos copiar: dos objetos no deben liberar la misma ventana.
    Ventana(const Ventana&) = delete;
    Ventana& operator=(const Ventana&) = delete;

private:
    SDL_Window* ventana_ = nullptr;
};

int main() {
    try {
        Ventana ventana("NovaEngine", 800, 600);
        SDL_Delay(3000);  // la ventana permanece abierta 3 segundos
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}