#pragma once

#include <iostream>
#include <string>

using namespace std;

// Guarda los datos de un producto de la cafeteria.
class Producto
{
private:
    int codigo;          // Identificador unico del producto.
    string nombre;       // Nombre que se muestra al usuario.
    string categoria;    // Categoria a la que pertenece.
    double precio;       // Precio de una unidad.
    bool disponible;     // Indica si se puede pedir.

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


// Guarda productos en un arreglo dinamico que puede crecer.
class ArregloProductos
{
private:
    Producto* productos; // Direccion del arreglo dinamico.
    int cantidad;        // Productos que estan guardados.
    int capacidad;       // Espacios disponibles en el arreglo.

    void ampliarArreglo();

    // Evita copiar el puntero que administra el arreglo.
    ArregloProductos(const ArregloProductos& otro);
    ArregloProductos& operator=(const ArregloProductos& otro);

public:
    ArregloProductos();
    ~ArregloProductos();

    bool agregarProducto(const Producto& producto);

    bool modificarProducto(int codigoActual, const Producto& productoNuevo);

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


// Guarda un producto y sus enlaces al hijo izquierdo y derecho.
struct NodoArbolProducto
{
    Producto dato;                    // Producto guardado en el nodo.
    NodoArbolProducto* izquierdo;     // Enlace al hijo con codigo menor.
    NodoArbolProducto* derecho;       // Enlace al hijo con codigo mayor.
};


// Organiza los productos en un arbol por codigo.
class ArbolProductos
{
private:
    NodoArbolProducto* raiz; // Primer nodo del arbol.

    NodoArbolProducto* insertar(
        NodoArbolProducto* nodo,
        const Producto& producto);

    NodoArbolProducto* eliminar(
        NodoArbolProducto* nodo,
        int codigo);

    NodoArbolProducto* buscar(
        NodoArbolProducto* nodo,
        int codigo) const;

    void mostrarInorden(NodoArbolProducto* nodo) const;
    void mostrarPreorden(NodoArbolProducto* nodo) const;
    void mostrarPostorden(NodoArbolProducto* nodo) const;

    void liberarArbol(NodoArbolProducto* nodo);

    // Evita compartir los nodos del arbol entre dos objetos.
    ArbolProductos(const ArbolProductos& otro);
    ArbolProductos& operator=(const ArbolProductos& otro);

public:
    ArbolProductos();
    ~ArbolProductos();

    void insertarProducto(const Producto& producto);

    bool modificarProducto(int codigoActual, const Producto& productoNuevo);

    bool buscarProducto(int codigo,
        Producto& encontrado) const;

    void mostrarInorden() const;
    void mostrarPreorden() const;
    void mostrarPostorden() const;
};


// Guarda los datos y el estado de un pedido.
class Pedido
{
private:
    int numeroPedido;           // Numero asignado al pedido.
    string nombreCliente;       // Cliente que realizo el pedido.
    int codigoProducto;         // Codigo del producto solicitado.
    string nombreProducto;      // Nombre guardado al crear el pedido.
    int cantidad;               // Unidades que solicito el cliente.
    double precioUnitario;      // Precio de cada unidad.
    double total;               // Cantidad multiplicada por el precio.
    string estado;              // Estado actual del pedido.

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


// Guarda un pedido y el enlace al siguiente nodo de la cola.
struct NodoCola
{
    Pedido dato;          // Pedido guardado en el nodo.
    NodoCola* siguiente;  // Enlace al siguiente pedido.
};


// Administra pedidos pendientes en orden FIFO.
class ColaPedidos
{
private:
    NodoCola* frente; // Primer pedido que se procesara.
    NodoCola* final;  // Ultimo pedido agregado.

    // Evita compartir los nodos de la cola entre dos objetos.
    ColaPedidos(const ColaPedidos& otra);
    ColaPedidos& operator=(const ColaPedidos& otra);

public:
    ColaPedidos();
    ~ColaPedidos();

    bool estaVacia() const;

    void encolar(const Pedido& pedido);

    bool desencolar(Pedido& pedido);

    bool verSiguiente(Pedido& pedido) const;

    void mostrarPedidos() const;
};


// Guarda un pedido y el enlace al siguiente pedido procesado.
struct NodoLista
{
    Pedido dato;          // Pedido procesado guardado en el nodo.
    NodoLista* siguiente; // Enlace al siguiente pedido.
};


// Administra los pedidos que ya fueron procesados.
class ListaProcesados
{
private:
    NodoLista* cabeza; // Primer pedido procesado de la lista.

    // Evita compartir los nodos de la lista entre dos objetos.
    ListaProcesados(const ListaProcesados& otra);
    ListaProcesados& operator=(const ListaProcesados& otra);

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


// Guarda una operacion y el enlace a la operacion anterior.
struct NodoHistorial
{
    string operacion;       // Descripcion de una operacion.
    NodoHistorial* siguiente; // Enlace a la operacion anterior.
};


// Administra las operaciones en orden LIFO.
class Historial
{
private:
    NodoHistorial* cima; // Operacion mas reciente de la pila.

    // Evita compartir los nodos de la pila entre dos objetos.
    Historial(const Historial& otro);
    Historial& operator=(const Historial& otro);

public:
    Historial();
    ~Historial();

    bool estaVacia() const;

    void apilar(string operacion);

    bool desapilar(string& operacion);

    void mostrarHistorial() const;
};


// Coordina los menus y las estructuras del sistema.
class SistemaCafeteria
{
private:
    ArregloProductos productos;       // Productos en el arreglo principal.
    ArbolProductos arbolProductos;    // Productos organizados por codigo.
    ColaPedidos colaPedidos;          // Pedidos que esperan procesamiento.
    ListaProcesados listaProcesados;   // Pedidos que ya se entregaron.
    Historial historial;               // Registro de operaciones.

    int siguienteNumeroPedido; // Numero para el proximo pedido.

    // Menus
    void mostrarMenuProductos();
    void mostrarMenuConsultas();
    void mostrarMenuArbol();

    // Gestion de productos
    // Carga los productos predeterminados al iniciar el sistema.
    void cargarProductosIniciales();
    void registrarProducto();
    void modificarProducto();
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
