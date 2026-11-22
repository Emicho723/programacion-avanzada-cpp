// Ejercicio 16: Alarma, AlarmaDeIncendio y AlarmaDeIntrusion (desde cero, funciones virtuales)
//
// Este archivo no tiene codigo de partida. Escribe tus propios includes, tus
// propias clases y tu propio main().
//
// Disena tres clases:
//
// Alarma: destructor virtual con cuerpo vacio. Metodo virtual int
// segundosDeAviso() que devuelve 10. Metodo int prioridad(), NO virtual, que
// devuelve 1.
//
// AlarmaDeIncendio: hereda publicamente de Alarma. Atributo privado pisos
// (int), asignado en un constructor AlarmaDeIncendio(int p). Sobrescribe
// segundosDeAviso() con override: devuelve pisos * 15. Tiene su propio
// metodo int prioridad() (tampoco virtual) que devuelve 3.
//
// AlarmaDeIntrusion: hereda publicamente de Alarma. Atributo privado
// sensores (int), asignado en el constructor. Sobrescribe segundosDeAviso()
// con override: devuelve sensores * 4.
//
// En main(): crea una AlarmaDeIncendio de 4 pisos y una AlarmaDeIntrusion
// de 9 sensores. Con un puntero Alarma* que apunte a la de incendio,
// imprime segundosDeAviso() y prioridad(). Despues imprime prioridad()
// llamada directamente sobre el objeto de incendio. Apunta el mismo puntero
// a la de intrusion e imprime segundosDeAviso(). Por ultimo, crea una Alarma
// comun e imprime su segundosDeAviso() a traves de un puntero Alarma*.
// Usa exactamente los textos de la salida esperada.
//
// Compilar: g++ -std=c++20 -Wall -Wextra -g -o ejercicio16 ejercicio16_alarmas.cpp
// Ejecutar: ./ejercicio16
//
// Salida esperada:
// Incendio por puntero, aviso: 60
// Incendio por puntero, prioridad: 1
// Incendio directa, prioridad: 3
// Intrusion por puntero, aviso: 36
// Alarma comun por puntero, aviso: 10

#include <iostream>

// Clase base Alarma
class Alarma {
public:
    // Destructor virtual
    virtual ~Alarma() {}

    // Devuelve los segundos de aviso
    virtual int segundosDeAviso() {
        return 10;
    }

    // Devuelve la prioridad
    int prioridad() {
        return 1;
    }
};

// Clase AlarmaDeIncendio que hereda de Alarma
class AlarmaDeIncendio : public Alarma {
private:
    int pisos;

public:
    // Constructor que asigna los pisos
    AlarmaDeIncendio(int p) {
        pisos = p;
    }

    // Sobrescribe el metodo segundosDeAviso
    int segundosDeAviso() override {
        return pisos * 15;
    }

    // Metodo prioridad propio de AlarmaDeIncendio
    int prioridad() {
        return 3;
    }
};

// Clase AlarmaDeIntrusion que hereda de Alarma
class AlarmaDeIntrusion : public Alarma {
private:
    int sensores;

public:
    // Constructor que asigna los sensores
    AlarmaDeIntrusion(int s) {
        sensores = s;
    }

    // Sobrescribe el metodo segundosDeAviso
    int segundosDeAviso() override {
        return sensores * 4;
    }
};

int main() {
    // Crear las alarmas
    AlarmaDeIncendio incendio(4);
    AlarmaDeIntrusion intrusion(9);

    // Crear un puntero que apunta a la alarma de incendio
    Alarma* alarma = &incendio;

    // Imprimir los segundos de aviso
    std::cout << "Incendio por puntero, aviso: "
              << alarma->segundosDeAviso() << std::endl;

    // Imprimir la prioridad a traves del puntero
    std::cout << "Incendio por puntero, prioridad: "
              << alarma->prioridad() << std::endl;

    // Imprimir la prioridad directamente desde el objeto
    std::cout << "Incendio directa, prioridad: "
              << incendio.prioridad() << std::endl;

    // Cambiar el puntero para que apunte a la alarma de intrusion
    alarma = &intrusion;

    // Imprimir los segundos de aviso de intrusion
    std::cout << "Intrusion por puntero, aviso: "
              << alarma->segundosDeAviso() << std::endl;

    // Crear una alarma comun
    Alarma comun;

    // Apuntar a la alarma comun
    alarma = &comun;

    // Imprimir los segundos de aviso de la alarma comun
    std::cout << "Alarma comun por puntero, aviso: "
              << alarma->segundosDeAviso() << std::endl;

    return 0;
}