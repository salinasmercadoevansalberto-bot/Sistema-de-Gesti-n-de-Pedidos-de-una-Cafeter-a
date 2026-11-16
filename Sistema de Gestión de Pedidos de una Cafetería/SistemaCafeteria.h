#pragma once

#pragma once

#include <iostream>
#include <string>

using namespace std;

// Clase Producto
class Producto
{
private:
    int codigo;
    string nombre;
    string categoria;
    double precio;
    bool disponible;

public:
    Producto();
    Producto(int codigo, string nombre, string categoria,
        double precio, bool disponible);

    int getCodigo() const;
    string getNombre() const;
    string getCategoria() const;
    double getPrecio() const;
    bool getDisponible() const;

    void setCodigo(int codigo);
    void setNombre(string nombre);
    void setCategoria(string categoria);
    void setPrecio(double precio);
    void setDisponible(bool disponible);

    void mostrarProducto() const;
};


// Arreglo dinamico de productos
class ArregloProductos
{
private:
    Producto* productos;
    int cantidad;
    int capacidad;

    void ampliarArreglo();

public:
    ArregloProductos();
    ~ArregloProductos();

    bool agregarProducto(const Producto& producto);

    void mostrarProductos() const;

    bool buscarSecuencial(int codigo,
        Producto& encontrado) const;

    bool buscarBinaria(int codigo,
        Producto& encontrado) const;

    void ordenarPorCodigo();
    void ordenarPorNombre();
    void ordenarPorPrecio();

    int getCantidad() const;
};


// Nodo del arbol de productos
struct NodoArbolProducto
{
    Producto dato;
    NodoArbolProducto* izquierdo;
    NodoArbolProducto* derecho;
};


// Arbol binario de busqueda
class ArbolProductos
{
private:
    NodoArbolProducto* raiz;

    NodoArbolProducto* insertar(
        NodoArbolProducto* nodo,
        const Producto& producto);

    NodoArbolProducto* buscar(
        NodoArbolProducto* nodo,
        int codigo) const;

    void mostrarInorden(NodoArbolProducto* nodo) const;
    void mostrarPreorden(NodoArbolProducto* nodo) const;
    void mostrarPostorden(NodoArbolProducto* nodo) const;

    void liberarArbol(NodoArbolProducto* nodo);

public:
    ArbolProductos();
    ~ArbolProductos();

    void insertarProducto(const Producto& producto);

    bool buscarProducto(int codigo,
        Producto& encontrado) const;

    void mostrarInorden() const;
    void mostrarPreorden() const;
    void mostrarPostorden() const;
};


// Clase Pedido
class Pedido
{
private:
    int numeroPedido;
    string nombreCliente;
    int codigoProducto;
    string nombreProducto;
    int cantidad;
    double precioUnitario;
    double total;
    string estado;

public:
    Pedido();

    Pedido(int numeroPedido, string nombreCliente,
        int codigoProducto, string nombreProducto,
        int cantidad, double precioUnitario);

    int getNumeroPedido() const;
    string getNombreCliente() const;
    int getCodigoProducto() const;
    string getNombreProducto() const;
    int getCantidad() const;
    double getPrecioUnitario() const;
    double getTotal() const;
    string getEstado() const;

    void setEstado(string estado);

    void calcularTotal();

    void mostrarPedido() const;
};


// Nodo de la cola
struct NodoCola
{
    Pedido dato;
    NodoCola* siguiente;
};


// Cola de pedidos pendientes
class ColaPedidos
{
private:
    NodoCola* frente;
    NodoCola* final;

public:
    ColaPedidos();
    ~ColaPedidos();

    bool estaVacia() const;

    void encolar(const Pedido& pedido);

    bool desencolar(Pedido& pedido);

    bool verSiguiente(Pedido& pedido) const;

    void mostrarPedidos() const;
};


// Nodo de la lista enlazada
struct NodoLista
{
    Pedido dato;
    NodoLista* siguiente;
};


// Lista de pedidos procesados
class ListaProcesados
{
private:
    NodoLista* cabeza;

public:
    ListaProcesados();
    ~ListaProcesados();

    void agregarPedido(const Pedido& pedido);

    void mostrarPedidos() const;

    bool buscarPedido(int numeroPedido,
        Pedido& encontrado) const;

    bool eliminarPedido(int numeroPedido);

    bool estaVacia() const;
};


// Nodo del historial
struct NodoHistorial
{
    string operacion;
    NodoHistorial* siguiente;
};


// Pila de historial de operaciones
class Historial
{
private:
    NodoHistorial* cima;

public:
    Historial();
    ~Historial();

    bool estaVacia() const;

    void apilar(string operacion);

    bool desapilar(string& operacion);

    void mostrarHistorial() const;
};


// Clase principal del sistema
class SistemaCafeteria
{
private:
    ArregloProductos productos;
    ArbolProductos arbolProductos;
    ColaPedidos colaPedidos;
    ListaProcesados listaProcesados;
    Historial historial;

    int siguienteNumeroPedido;

    // Menus
    void mostrarMenuProductos();
    void mostrarMenuConsultas();
    void mostrarMenuArbol();

    // Gestion de productos
    void registrarProducto();
    void listarProductos();
    void ordenarProductos();
    void buscarProducto();

    // Gestion de pedidos
    void registrarPedido();
    void verPedidosPendientes();
    void procesarPedido();
    void consultarPedidos();

    // Historial
    void registrarOperacion(string operacion);
    void verHistorial();

public:
    SistemaCafeteria();

    void mostrarMenu();
};
