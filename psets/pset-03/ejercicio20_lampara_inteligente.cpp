// Ejercicio 20: Encendible, Regulable y LamparaInteligente (desde cero, dos interfaces)
//
// Este archivo no tiene codigo de partida. Escribe tus propios includes, tus
// propias clases y tu propio main().
//
// Disena dos interfaces (clases con destructor virtual vacio y solo
// funciones virtuales puras, sin atributos) y una clase que implementa las
// dos:
//
// Encendible: void encender(), void apagar(), bool estaEncendido().
//
// Regulable: int nivel(), void subir(), void bajar().
//
// LamparaInteligente: hereda publicamente de Encendible y de Regulable.
// Atributos privados encendida (bool) y brillo (int), que el constructor
// sin parametros pone en false y 0. Reglas:
// - encender() la enciende y, si el brillo esta en 0, lo pone en 5.
// - apagar() la apaga y pone el brillo en 0.
// - subir() suma 1 al brillo, sin pasar de 10, solo si esta encendida.
// - bajar() resta 1 al brillo, sin bajar de 1, solo si esta encendida.
// - nivel() devuelve el brillo; estaEncendido(), encendida.
//
// Una funcion libre void subirAlMaximo(Regulable* r) que llama subir()
// hasta que nivel() sea 10, y una funcion libre void apagarSiEstaEncendido(
// Encendible* e) que apaga solo si esta encendido.
//
// En main(): crea una LamparaInteligente y dos punteros a ella, uno
// Encendible* y uno Regulable*. Imprime el estado con los textos de la
// salida esperada: encendida al inicio; llama subir() estando apagada e
// imprime el nivel; enciende e imprime el nivel; sube al maximo con la
// funcion libre e imprime el nivel; baja una vez e imprime el nivel; apaga
// con la funcion libre e imprime si esta encendida y el nivel. Usa
// std::boolalpha para los bool.
//
// Compilar: g++ -std=c++20 -Wall -Wextra -g -o ejercicio20 ejercicio20_lampara_inteligente.cpp
// Ejecutar: ./ejercicio20
//
// Salida esperada:
// Encendida al inicio: false
// Nivel tras subir apagada: 0
// Nivel al encender: 5
// Nivel al maximo: 10
// Nivel tras bajar: 9
// Encendida al final: false
// Nivel al final: 0

#include <iostream>

// Interfaz Encendible
class Encendible {
public:
    // Destructor virtual
    virtual ~Encendible() {}

    // Funciones virtuales puras
    virtual void encender() = 0;
    virtual void apagar() = 0;
    virtual bool estaEncendido() = 0;
};

// Interfaz Regulable
class Regulable {
public:
    // Destructor virtual
    virtual ~Regulable() {}

    // Funciones virtuales puras
    virtual int nivel() = 0;
    virtual void subir() = 0;
    virtual void bajar() = 0;
};

// Clase LamparaInteligente que hereda de las dos interfaces
class LamparaInteligente : public Encendible, public Regulable {
private:
    bool encendida;
    int brillo;

public:
    // Constructor que inicia la lampara apagada
    LamparaInteligente() {
        encendida = false;
        brillo = 0;
    }

    // Enciende la lampara
    void encender() override {
        encendida = true;

        if (brillo == 0) {
            brillo = 5;
        }
    }

    // Apaga la lampara
    void apagar() override {
        encendida = false;
        brillo = 0;
    }

    // Devuelve si esta encendida
    bool estaEncendido() override {
        return encendida;
    }

    // Devuelve el nivel de brillo
    int nivel() override {
        return brillo;
    }

    // Sube el brillo si esta encendida
    void subir() override {
        if (encendida && brillo < 10) {
            brillo++;
        }
    }

    // Baja el brillo si esta encendida
    void bajar() override {
        if (encendida && brillo > 1) {
            brillo--;
        }
    }
};

// Funcion que sube el brillo hasta llegar a 10
void subirAlMaximo(Regulable* r) {
    while (r->nivel() < 10) {
        r->subir();
    }
}

// Funcion que apaga la lampara si esta encendida
void apagarSiEstaEncendido(Encendible* e) {
    if (e->estaEncendido()) {
        e->apagar();
    }
}

int main() {
    // Crear la lampara inteligente
    LamparaInteligente lampara;

    // Crear los punteros a las interfaces
    Encendible* encendible = &lampara;
    Regulable* regulable = &lampara;

    // Mostrar si esta encendida al inicio
    std::cout << std::boolalpha;
    std::cout << "Encendida al inicio: "
              << encendible->estaEncendido() << std::endl;

    // Intentar subir el brillo estando apagada
    regulable->subir();

    std::cout << "Nivel tras subir apagada: "
              << regulable->nivel() << std::endl;

    // Encender la lampara
    encendible->encender();

    std::cout << "Nivel al encender: "
              << regulable->nivel() << std::endl;

    // Subir el brillo al maximo
    subirAlMaximo(regulable);

    std::cout << "Nivel al maximo: "
              << regulable->nivel() << std::endl;

    // Bajar el brillo una vez
    regulable->bajar();

    std::cout << "Nivel tras bajar: "
              << regulable->nivel() << std::endl;

    // Apagar la lampara usando la funcion libre
    apagarSiEstaEncendido(encendible);

    std::cout << "Encendida al final: "
              << encendible->estaEncendido() << std::endl;

    std::cout << "Nivel al final: "
              << regulable->nivel() << std::endl;

    return 0;
}