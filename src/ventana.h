#pragma once

#include <SDL3/SDL.h>
#include <string>

class Ventana {
public:
    Ventana(const std::string& titulo, int ancho, int alto);
    ~Ventana();

    SDL_Window* obtener() const;

    Ventana(const Ventana&) = delete;
    Ventana& operator=(const Ventana&) = delete;

private:
    SDL_Window* ventana_ = nullptr;
};