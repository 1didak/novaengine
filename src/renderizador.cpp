#include "renderizador.h"
#include <stdexcept>

Renderizador::Renderizador(SDL_Window* ventana) {
    renderizador_ = SDL_CreateRenderer(ventana, nullptr);

    if (renderizador_ == nullptr) {
        throw std::runtime_error(SDL_GetError());
    }
}

Renderizador::~Renderizador() {
   
    if (renderizador_ != nullptr) {
        SDL_DestroyRenderer(renderizador_);
    }

    SDL_SetRenderVSync(renderizador_, 1);
}

void Renderizador::limpiar(Uint8 rojo, Uint8 verde, Uint8 azul) {
   

    SDL_SetRenderDrawColor(renderizador_,rojo, verde, azul, 255);


    SDL_RenderClear(renderizador_);
}

void Renderizador::presentar() {

    SDL_RenderPresent(renderizador_);


}