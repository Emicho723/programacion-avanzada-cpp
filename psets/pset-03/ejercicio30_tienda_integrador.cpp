// Ejercicio 30: la Tienda del campus (desde cero, integrador del PSet)
//
// Este archivo no tiene codigo de partida. Escribe tus propios includes,
// tus propias clases, tu plantilla y tu propio main(). Es el ejercicio mas
// largo del PSet a proposito: junta polimorfismo, una clase abstracta,
// unique_ptr dentro de un vector, una plantilla, algoritmos con lambdas,
// excepciones y std::optional.
//
// Producto: clase abstracta. Atributos privados codigo (int) y precio
// (double). Metodo void setDatos(int c, double p) que los asigna sin
// validar, getters int getCodigo() y double getPrecio(), destructor virtual
// vacio y una funcion virtual pura double precioFinal().
//
// Tres clases derivadas, publicas, cada una con un constructor que llama
// setDatos:
// - ProductoNormal(int codigo, double precio): precioFinal es el precio.
// - ProductoEnOferta(int codigo, double precio, double porcentaje):
//   precioFinal es el precio con el porcentaje de descuento aplicado
//   (precio * (1 - porcentaje / 100)).
// - ProductoPorPeso(int codigo, double precioPorKilo, double kilos): el
//   precio guardado es el precio por kilo, y precioFinal es precio * kilos.
//
// Una plantilla de funcion T mayorDe(std::vector<T> valores) que devuelve
// el mayor valor del vector con std::max_element (o T() si esta vacio).
//
// Tienda: atributo privado std::vector<std::unique_ptr<Producto>>
// productos. Metodos:
// - void agregar(std::unique_ptr<Producto> producto): si el precio del
//   producto es menor o igual a 0, lanza std::invalid_argument("precio no
//   positivo"); si ya hay un producto con el mismo codigo, lanza
//   std::invalid_argument("codigo repetido"). Si no, lo mueve al final del
//   vector con std::move.
// - int cantidad(): cuantos productos hay.
// - std::optional<double> precioDe(int codigo): el precio final del
//   producto con ese codigo, o vacio si no esta.
// - std::vector<double> preciosFinales(): los precios finales, en el orden
//   en que se agregaron.
// - double total(): la suma de los precios finales, con std::accumulate
//   sobre preciosFinales().
// - int cuantosBajo(double limite): cuantos precios finales son menores
//   que limite, con std::count_if y una lambda que captura limite.
// - std::optional<int> codigoMasCaro(): el codigo del producto de mayor
//   precio final, o vacio si no hay productos.
//
// Para recorrer el vector de unique_ptr usa un ciclo por posicion
// (productos[i]->precioFinal()): un for de rango copiaria cada unique_ptr,
// y un unique_ptr no se puede copiar.
//
// En main(), con los textos de la salida esperada:
// 1. Agrega, cada uno en su propio try con un catch de
//    std::invalid_argument por referencia constante que imprime "No se
//    agrego: " y e.what(): un ProductoNormal 101 a 2.5, un ProductoEnOferta
//    205 a 10 con 20% de descuento, un ProductoPorPeso 310 a 4 por kilo con
//    1.5 kilos, un ProductoNormal 101 a 3, y un ProductoNormal 400 a 0. Crea
//    cada uno con std::make_unique y pasalo con std::move.
// 2. Imprime la cantidad de productos, el total, cuantos cuestan menos de
//    7, el codigo del mas caro (con *), el precio del 310 (con value_or(0))
//    y el del 999 (con has_value: si no esta, imprime "no existe").
// 3. Imprime el mayor precio final usando mayorDe sobre preciosFinales().
//
// Compilar: g++ -std=c++20 -Wall -Wextra -g -o ejercicio30 ejercicio30_tienda_integrador.cpp
// Ejecutar: ./ejercicio30
//
// Salida esperada:
// No se agrego: codigo repetido
// No se agrego: precio no positivo
// Productos: 3
// Total: 16.5
// Cuestan menos de 7: 2
// Mas caro: 205
// Precio del 310: 6
// Precio del 999: no existe
// Mayor precio final: 8

#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>

// Clase abstracta Producto
class Producto {
private:
    int codigo;
    double precio;

public:
    // Asigna el codigo y el precio
    void setDatos(int c, double p) {
        codigo = c;
        precio = p;
    }

    // Devuelve el codigo
    int getCodigo() {
        return codigo;
    }

    // Devuelve el precio
    double getPrecio() {
        return precio;
    }

    // Destructor virtual
    virtual ~Producto() {}

    // Calcula el precio final
    virtual double precioFinal() = 0;
};

// Producto normal
class ProductoNormal : public Producto {
public:
    // Constructor
    ProductoNormal(int codigo, double precio) {
        setDatos(codigo, precio);
    }

    // Devuelve el precio sin cambios
    double precioFinal() override {
        return getPrecio();
    }
};

// Producto con descuento
class ProductoEnOferta : public Producto {
private:
    double porcentaje;

public:
    // Constructor
    ProductoEnOferta(int codigo, double precio, double porcentaje) {
        setDatos(codigo, precio);
        this->porcentaje = porcentaje;
    }

    // Calcula el precio con descuento
    double precioFinal() override {
        return getPrecio() * (1 - porcentaje / 100);
    }
};

// Producto vendido por peso
class ProductoPorPeso : public Producto {
private:
    double kilos;

public:
    // Constructor
    ProductoPorPeso(int codigo, double precioPorKilo, double kilos) {
        setDatos(codigo, precioPorKilo);
        this->kilos = kilos;
    }

    // Calcula el precio segun los kilos
    double precioFinal() override {
        return getPrecio() * kilos;
    }
};

// Plantilla que devuelve el mayor valor
template <typename T>
T mayorDe(std::vector<T> valores) {
    if (valores.empty()) {
        return T();
    }

    auto it = std::max_element(valores.begin(), valores.end());

    return *it;
}

// Clase Tienda
class Tienda {
private:
    std::vector<std::unique_ptr<Producto>> productos;

public:
    // Agrega un producto a la tienda
    void agregar(std::unique_ptr<Producto> producto) {
        // Verificar que el precio sea positivo
        if (producto->getPrecio() <= 0) {
            throw std::invalid_argument("precio no positivo");
        }

        // Verificar que no exista otro producto con el mismo codigo
        for (int i = 0; i < productos.size(); i++) {
            if (productos[i]->getCodigo() == producto->getCodigo()) {
                throw std::invalid_argument("codigo repetido");
            }
        }

        // Agregar el producto al vector
        productos.push_back(std::move(producto));
    }

    // Devuelve la cantidad de productos
    int cantidad() {
        return productos.size();
    }

    // Busca el precio final de un producto
    std::optional<double> precioDe(int codigo) {
        for (int i = 0; i < productos.size(); i++) {
            if (productos[i]->getCodigo() == codigo) {
                return productos[i]->precioFinal();
            }
        }

        return std::nullopt;
    }

    // Devuelve un vector con los precios finales
    std::vector<double> preciosFinales() {
        std::vector<double> precios;

        for (int i = 0; i < productos.size(); i++) {
            precios.push_back(productos[i]->precioFinal());
        }

        return precios;
    }

    // Calcula el total de todos los productos
    double total() {
        std::vector<double> precios = preciosFinales();

        return std::accumulate(precios.begin(), precios.end(), 0.0);
    }

    // Cuenta los productos que cuestan menos que el limite
    int cuantosBajo(double limite) {
        std::vector<double> precios = preciosFinales();

        return std::count_if(precios.begin(), precios.end(),
            [limite](double precio) {
                return precio < limite;
            });
    }

    // Busca el codigo del producto mas caro
    std::optional<int> codigoMasCaro() {
        if (productos.empty()) {
            return std::nullopt;
        }

        auto it = std::max_element(
            productos.begin(), productos.end(),
            [](const std::unique_ptr<Producto>& a,
               const std::unique_ptr<Producto>& b) {
                return a->precioFinal() < b->precioFinal();
            }
        );

        return (*it)->getCodigo();
    }
};

int main() {
    // Crear la tienda
    Tienda tienda;

    // Agregar un producto normal
    try {
        tienda.agregar(std::make_unique<ProductoNormal>(101, 2.5));
    }
    catch (const std::invalid_argument& e) {
        std::cout << "No se agrego: " << e.what() << std::endl;
    }

    // Agregar un producto en oferta
    try {
        tienda.agregar(std::make_unique<ProductoEnOferta>(205, 10, 20));
    }
    catch (const std::invalid_argument& e) {
        std::cout << "No se agrego: " << e.what() << std::endl;
    }

    // Agregar un producto por peso
    try {
        tienda.agregar(std::make_unique<ProductoPorPeso>(310, 4, 1.5));
    }
    catch (const std::invalid_argument& e) {
        std::cout << "No se agrego: " << e.what() << std::endl;
    }

    // Intentar agregar un producto con codigo repetido
    try {
        tienda.agregar(std::make_unique<ProductoNormal>(101, 3));
    }
    catch (const std::invalid_argument& e) {
        std::cout << "No se agrego: " << e.what() << std::endl;
    }

    // Intentar agregar un producto con precio no positivo
    try {
        tienda.agregar(std::make_unique<ProductoNormal>(400, 0));
    }
    catch (const std::invalid_argument& e) {
        std::cout << "No se agrego: " << e.what() << std::endl;
    }

    // Imprimir la cantidad de productos
    std::cout << "Productos: "
              << tienda.cantidad() << std::endl;

    // Imprimir el total
    std::cout << "Total: "
              << tienda.total() << std::endl;

    // Imprimir cuantos cuestan menos de 7
    std::cout << "Cuestan menos de 7: "
              << tienda.cuantosBajo(7) << std::endl;

    // Imprimir el codigo del producto mas caro
    std::cout << "Mas caro: "
              << *tienda.codigoMasCaro() << std::endl;

    // Imprimir el precio del producto 310
    std::cout << "Precio del 310: "
              << tienda.precioDe(310).value_or(0) << std::endl;

    // Imprimir el precio del producto 999
    std::optional<double> precio999 = tienda.precioDe(999);

    std::cout << "Precio del 999: ";
    if (precio999.has_value()) {
        std::cout << precio999.value() << std::endl;
    } else {
        std::cout << "no existe" << std::endl;
    }

    // Imprimir el mayor precio final
    std::cout << "Mayor precio final: "
              << mayorDe(tienda.preciosFinales()) << std::endl;

    return 0;
}