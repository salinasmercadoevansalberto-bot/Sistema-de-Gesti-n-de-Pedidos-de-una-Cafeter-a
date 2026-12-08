#include "../Encabezados/SistemaCafeteria.h"

using namespace std;

// Inicia el arbol sin nodos.
ArbolProductos::ArbolProductos()
{
    raiz = nullptr;
}

// Libera todos los nodos del arbol.
ArbolProductos::~ArbolProductos()
{
    liberarArbol(raiz);
}

// Inserta un producto de acuerdo con su codigo.
NodoArbolProducto* ArbolProductos::insertar(NodoArbolProducto* nodo, const Producto& producto)
{
    if (nodo == nullptr)
    {
        NodoArbolProducto* nuevo = new NodoArbolProducto();
        nuevo->dato = producto;
        nuevo->izquierdo = nullptr;
        nuevo->derecho = nullptr;
        return nuevo;
    }

    if (producto.getCodigo() < nodo->dato.getCodigo())
    {
        nodo->izquierdo = insertar(nodo->izquierdo, producto);
    }
    else if (producto.getCodigo() > nodo->dato.getCodigo())
    {
        nodo->derecho = insertar(nodo->derecho, producto);
    }

    return nodo;
}

// Elimina un nodo y conserva la organizacion del arbol por codigo.
NodoArbolProducto* ArbolProductos::eliminar(NodoArbolProducto* nodo, int codigo)
{
    if (nodo == nullptr)
    {
        return nullptr;
    }

    if (codigo < nodo->dato.getCodigo())
    {
        nodo->izquierdo = eliminar(nodo->izquierdo, codigo);
    }
    else if (codigo > nodo->dato.getCodigo())
    {
        nodo->derecho = eliminar(nodo->derecho, codigo);
    }
    else
    {
        if (nodo->izquierdo == nullptr)
        {
            NodoArbolProducto* hijo = nodo->derecho;
            delete nodo;
            return hijo;
        }

        if (nodo->derecho == nullptr)
        {
            NodoArbolProducto* hijo = nodo->izquierdo;
            delete nodo;
            return hijo;
        }

        NodoArbolProducto* sucesor = nodo->derecho;
        while (sucesor->izquierdo != nullptr)
        {
            sucesor = sucesor->izquierdo;
        }

        nodo->dato = sucesor->dato;
        nodo->derecho = eliminar(nodo->derecho, sucesor->dato.getCodigo());
    }

    return nodo;
}

// Busca recursivamente el codigo en el arbol.
NodoArbolProducto* ArbolProductos::buscar(NodoArbolProducto* nodo, int codigo) const
{
    if (nodo == nullptr || nodo->dato.getCodigo() == codigo)
    {
        return nodo;
    }

    if (codigo < nodo->dato.getCodigo())
    {
        return buscar(nodo->izquierdo, codigo);
    }

    return buscar(nodo->derecho, codigo);
}

// Muestra el arbol en orden izquierdo, raiz y derecho.
void ArbolProductos::mostrarInorden(NodoArbolProducto* nodo) const
{
    if (nodo != nullptr)
    {
        mostrarInorden(nodo->izquierdo);
        nodo->dato.mostrarProducto();
        mostrarInorden(nodo->derecho);
    }
}

// Muestra el arbol en orden raiz, izquierdo y derecho.
void ArbolProductos::mostrarPreorden(NodoArbolProducto* nodo) const
{
    if (nodo != nullptr)
    {
        nodo->dato.mostrarProducto();
        mostrarPreorden(nodo->izquierdo);
        mostrarPreorden(nodo->derecho);
    }
}

// Muestra el arbol en orden izquierdo, derecho y raiz.
void ArbolProductos::mostrarPostorden(NodoArbolProducto* nodo) const
{
    if (nodo != nullptr)
    {
        mostrarPostorden(nodo->izquierdo);
        mostrarPostorden(nodo->derecho);
        nodo->dato.mostrarProducto();
    }
}

// Elimina los nodos del arbol usando recorrido postorden.
void ArbolProductos::liberarArbol(NodoArbolProducto* nodo)
{
    if (nodo != nullptr)
    {
        liberarArbol(nodo->izquierdo);
        liberarArbol(nodo->derecho);
        delete nodo;
    }
}

// Agrega un producto empezando desde la raiz.
void ArbolProductos::insertarProducto(const Producto& producto)
{
    raiz = insertar(raiz, producto);
}

// Actualiza un producto y lo reubica si cambia su codigo.
bool ArbolProductos::modificarProducto(int codigoActual, const Producto& productoNuevo)
{
    NodoArbolProducto* productoActual = buscar(raiz, codigoActual);

    if (productoActual == nullptr)
    {
        return false;
    }

    if (codigoActual == productoNuevo.getCodigo())
    {
        productoActual->dato = productoNuevo;
        return true;
    }

    if (buscar(raiz, productoNuevo.getCodigo()) != nullptr)
    {
        return false;
    }

    raiz = eliminar(raiz, codigoActual);
    raiz = insertar(raiz, productoNuevo);
    return true;
}

// Busca un producto y copia sus datos si existe.
bool ArbolProductos::buscarProducto(int codigo, Producto& encontrado) const
{
    NodoArbolProducto* resultado = buscar(raiz, codigo);

    if (resultado == nullptr)
    {
        return false;
    }

    encontrado = resultado->dato;
    return true;
}

// Inicia el recorrido inorden desde la raiz del arbol.
void ArbolProductos::mostrarInorden() const
{
    mostrarInorden(raiz);
}

// Inicia el recorrido preorden desde la raiz del arbol.
void ArbolProductos::mostrarPreorden() const
{
    mostrarPreorden(raiz);
}

// Inicia el recorrido postorden desde la raiz del arbol.
void ArbolProductos::mostrarPostorden() const
{
    mostrarPostorden(raiz);
}
