#include "ventana.h"
#include <stdexcept>

Ventana::Ventana(const std::string& titulo, int ancho, int alto) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(SDL_GetError());
    }

    ventana_ = SDL_CreateWindow(titulo.c_str(), ancho, alto, 0);

    if (ventana_ == nullptr) {
        std::string error = SDL_GetError();
        SDL_Quit();
        throw std::runtime_error(error);
    }
}

Ventana::~Ventana() {
    if (ventana_ != nullptr) {
        SDL_DestroyWindow(ventana_);
    }
    SDL_Quit();
}

SDL_Window* Ventana::obtener() const {
    return ventana_;
}