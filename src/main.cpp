#include "ventana.h"
#include "renderizador.h"
#include <exception>
#include <iostream>



int main() {
    try {
        Ventana ventana("NovaEngine", 800, 600);

        Renderizador render(ventana.obtener());


        Uint64 anterior = SDL_GetPerformanceCounter();
        const double frecuencia = static_cast<double>(SDL_GetPerformanceFrequency());

        double tiempo_total = 0.0;
        double contador_segundos = 0.0;

        bool ejecutando = true;

        while (ejecutando) {
            Uint64 actual = SDL_GetPerformanceCounter();
            double delta_time = static_cast<double>(actual - anterior) / frecuencia;
            anterior = actual;

            SDL_Event evento;
            while (SDL_PollEvent(&evento)) {

                if (evento.type == SDL_EVENT_KEY_DOWN && evento.key.key == SDLK_ESCAPE) {
                    ejecutando = false;
                }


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

            render.limpiar(30,30,80);
            render.presentar();


        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}