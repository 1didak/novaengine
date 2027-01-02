#pragma once

#include <SDL3/SDL.h>

class Renderizador {
public:
    explicit Renderizador(SDL_Window* ventana);
    ~Renderizador();

    void limpiar(Uint8 rojo, Uint8 verde, Uint8 azul);

    void presentar();

   


private:
    SDL_Renderer* renderizador_ = nullptr;
};