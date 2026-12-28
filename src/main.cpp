#include <iostream>
#include <string>
#include <memory>

class Recurso {
public:
    Recurso(std::string nombre) : nombre_(nombre) {

        std::cout << "Adquirido:" << nombre_ << "\n";
    }

    ~Recurso() {
        std::cout << "Liberado:" << nombre_ << "\n";
    }

private:
    std::string nombre_;
};

void consumir(std::unique_ptr<Recurso> r) {
    std::cout << "Dentro de consumir\n";
}

int main() {
    std::cout << "Inicio\n";

    {
        std::unique_ptr<Recurso> e = std::make_unique<Recurso>("E");
        std::cout << "Antes de consumir\n";
        consumir(std::move(e));
        std::cout << "Despues de consumir\n";
    }

    std::cout << "Fuera del bloque\n";
    return 0;
}