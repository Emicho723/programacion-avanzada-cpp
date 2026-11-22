// Ejercicio 17: Vehiculo, Camion y Bus en el peaje (desde cero, arreglo de punteros a la base)
//
// Este archivo no tiene codigo de partida. Escribe tus propios includes, tus
// propias clases y tu propio main().
//
// Disena tres clases:
//
// Vehiculo: atributo privado tarifaBase (double). Constructor sin
// parametros que la pone en 0, y metodo void setTarifaBase(double t) que la
// asigna sin validar. Getter double getTarifaBase(). Destructor virtual con
// cuerpo vacio. Metodo virtual double peaje() que devuelve tarifaBase.
//
// Camion: hereda publicamente de Vehiculo. Atributo privado ejes (int).
// Constructor Camion(double tarifa, int e) que llama setTarifaBase(tarifa)
// y asigna ejes. peaje() con override: tarifa base mas 1.5 por cada eje.
//
// Bus: hereda publicamente de Vehiculo. Atributo privado pasajeros (int).
// Constructor Bus(double tarifa, int p), igual que Camion. peaje() con
// override: el doble de la tarifa base si lleva mas de 30 pasajeros; si no,
// la tarifa base.
//
// Una funcion libre double recaudacion(Vehiculo* fila[], int cantidad) que
// suma el peaje de cada vehiculo de la fila, llamandolo a traves del
// puntero.
//
// En main(): crea un Vehiculo comun con tarifa base 1, un Camion con tarifa
// 2 y 4 ejes, un Bus con tarifa 2 y 45 pasajeros, y un Bus con tarifa 2 y
// 12 pasajeros. Ponlos en un arreglo de 4 punteros Vehiculo*, en ese orden.
// Imprime el peaje de cada uno con un ciclo, y despues la recaudacion total.
//
// Compilar: g++ -std=c++20 -Wall -Wextra -g -o ejercicio17 ejercicio17_peaje.cpp
// Ejecutar: ./ejercicio17
//
// Salida esperada:
// Vehiculo 0 paga: 1
// Vehiculo 1 paga: 8
// Vehiculo 2 paga: 4
// Vehiculo 3 paga: 2
// Recaudacion: 15

#include <iostream>

// Clase base Vehiculo
class Vehiculo {
private:
    double tarifaBase;

public:
    // Constructor que inicia la tarifa en 0
    Vehiculo() {
        tarifaBase = 0;
    }

    // Asigna la tarifa base
    void setTarifaBase(double t) {
        tarifaBase = t;
    }

    // Devuelve la tarifa base
    double getTarifaBase() {
        return tarifaBase;
    }

    // Destructor virtual
    virtual ~Vehiculo() {}

    // Devuelve el peaje del vehiculo
    virtual double peaje() {
        return tarifaBase;
    }
};

// Clase Camion que hereda de Vehiculo
class Camion : public Vehiculo {
private:
    int ejes;

public:
    // Constructor que asigna la tarifa y los ejes
    Camion(double tarifa, int e) {
        setTarifaBase(tarifa);
        ejes = e;
    }

    // Calcula el peaje del camion
    double peaje() override {
        return getTarifaBase() + 1.5 * ejes;
    }
};

// Clase Bus que hereda de Vehiculo
class Bus : public Vehiculo {
private:
    int pasajeros;

public:
    // Constructor que asigna la tarifa y los pasajeros
    Bus(double tarifa, int p) {
        setTarifaBase(tarifa);
        pasajeros = p;
    }

    // Calcula el peaje del bus
    double peaje() override {
        if (pasajeros > 30) {
            return getTarifaBase() * 2;
        }

        return getTarifaBase();
    }
};

// Funcion que calcula la recaudacion total
double recaudacion(Vehiculo* fila[], int cantidad) {
    double total = 0;

    // Recorre el arreglo y suma los peajes
    for (int i = 0; i < cantidad; i++) {
        total += fila[i]->peaje();
    }

    return total;
}

int main() {
    // Crear los vehiculos
    Vehiculo v;
    v.setTarifaBase(1);

    Camion c(2, 4);
    Bus b1(2, 45);
    Bus b2(2, 12);

    // Crear el arreglo de punteros a Vehiculo
    Vehiculo* fila[4] = {&v, &c, &b1, &b2};

    // Imprimir el peaje de cada vehiculo
    for (int i = 0; i < 4; i++) {
        std::cout << "Vehiculo " << i << " paga: "
                  << fila[i]->peaje() << std::endl;
    }

    // Imprimir la recaudacion total
    std::cout << "Recaudacion: " << recaudacion(fila, 4) << std::endl;

    return 0;
}