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

        Uint64 anterior = SDL_GetPerformanceCounter();
        const double frecuencia = static_cast<double>(SDL_GetPerformanceFrequency());

        double tiempo_total = 0.0;
        double contador_segundos = 0.0;

        while (ejecutando) {
            SDL_Event evento;
            Uint64 actual = SDL_GetPerformanceCounter();
            double delta_time = static_cast<double>(actual - anterior) / frecuencia;
            anterior = actual;

            while (SDL_PollEvent(&evento)) {
                if (evento.type == SDL_EVENT_QUIT) {
                    ejecutando = false;
                }
            }
            tiempo_total += delta_time;
            contador_segundos += delta_time;

            if (contador_segundos >= 1.0) {
                std::cout << "Han pasado " << static_cast<int>(tiempo_total) << " segundos\n";
                contador_segundos -= 1.0;
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}