// Ejercicio 19: Envio, EnvioNacional y EnvioInternacional (desde cero, clase abstracta)
//
// Este archivo no tiene codigo de partida. Escribe tus propios includes, tus
// propias clases y tu propio main().
//
// Disena tres clases:
//
// Envio: clase abstracta, que no se puede instanciar. Destructor virtual
// con cuerpo vacio y una funcion virtual pura double costo().
//
// EnvioNacional: hereda publicamente de Envio. Atributo privado pesoKg
// (double), asignado en el constructor; si el peso recibido es negativo,
// guarda 0. costo() con override: 2 mas 1.5 por kilo.
//
// EnvioInternacional: igual que EnvioNacional, pero costo() devuelve 10
// mas 4 por kilo.
//
// Dos funciones libres:
// - void imprimirCosto(Envio* envio): imprime "Costo: " y el costo.
// - Envio* masBarato(Envio* a, Envio* b): el de menor costo; si cuestan lo
//   mismo, a.
//
// En main(): crea un EnvioNacional de 3 kg, un EnvioInternacional de 0.5 kg
// y un EnvioNacional de -4 kg. Imprime el costo de los tres en ese orden
// con imprimirCosto. Despues imprime el costo del mas barato entre el
// nacional de 3 kg y el internacional, con el texto de la salida esperada.
//
// Compilar: g++ -std=c++20 -Wall -Wextra -g -o ejercicio19 ejercicio19_envios_abstractos.cpp
// Ejecutar: ./ejercicio19
//
// Salida esperada:
// Costo: 6.5
// Costo: 12
// Costo: 2
// El mas barato cuesta 6.5

#include <iostream>

// Clase base abstracta Envio
class Envio {
public:
    // Destructor virtual
    virtual ~Envio() {}

    // Funcion virtual pura
    virtual double costo() = 0;
};

// Clase EnvioNacional que hereda de Envio
class EnvioNacional : public Envio {
private:
    double pesoKg;

public:
    // Constructor que asigna el peso
    EnvioNacional(double peso) {
        if (peso < 0) {
            pesoKg = 0;
        } else {
            pesoKg = peso;
        }
    }

    // Calcula el costo del envio nacional
    double costo() override {
        return 2 + 1.5 * pesoKg;
    }
};

// Clase EnvioInternacional que hereda de Envio
class EnvioInternacional : public Envio {
private:
    double pesoKg;

public:
    // Constructor que asigna el peso
    EnvioInternacional(double peso) {
        if (peso < 0) {
            pesoKg = 0;
        } else {
            pesoKg = peso;
        }
    }

    // Calcula el costo del envio internacional
    double costo() override {
        return 10 + 4 * pesoKg;
    }
};

// Funcion que imprime el costo de un envio
void imprimirCosto(Envio* envio) {
    std::cout << "Costo: " << envio->costo() << std::endl;
}

// Funcion que devuelve el envio mas barato
Envio* masBarato(Envio* a, Envio* b) {
    if (a->costo() <= b->costo()) {
        return a;
    }

    return b;
}

int main() {
    // Crear los tres envios
    EnvioNacional nacional(3);
    EnvioInternacional internacional(0.5);
    EnvioNacional nacionalNegativo(-4);

    // Imprimir los costos de los tres envios
    imprimirCosto(&nacional);
    imprimirCosto(&internacional);
    imprimirCosto(&nacionalNegativo);

    // Buscar el envio mas barato
    Envio* barato = masBarato(&nacional, &internacional);

    // Imprimir el costo del envio mas barato
    std::cout << "El mas barato cuesta "
              << barato->costo() << std::endl;

    return 0;
}