#include "../Encabezados/SistemaCafeteria.h"

using namespace std;

// Inicia la cola sin pedidos.
ColaPedidos::ColaPedidos()
{
    frente = nullptr;
    final = nullptr;
}

// Libera los nodos que queden en la cola.
ColaPedidos::~ColaPedidos()
{
    while (frente != nullptr)
    {
        NodoCola* temporal = frente;
        frente = frente->siguiente;
        delete temporal;
    }
    final = nullptr;
}

// Indica si la cola no tiene pedidos.
bool ColaPedidos::estaVacia() const
{
    return frente == nullptr;
}

// Agrega un pedido al final de la cola.
void ColaPedidos::encolar(const Pedido& pedido)
{
    NodoCola* nuevo = new NodoCola();
    nuevo->dato = pedido;
    nuevo->siguiente = nullptr;

    if (estaVacia())
    {
        frente = nuevo;
        final = nuevo;
    }
    else
    {
        final->siguiente = nuevo;
        final = nuevo;
    }
}

// Quita el primer pedido y lo devuelve mediante el parametro.
bool ColaPedidos::desencolar(Pedido& pedido)
{
    if (estaVacia())
    {
        return false;
    }

    NodoCola* temporal = frente;
    pedido = temporal->dato;
    frente = frente->siguiente;

    if (frente == nullptr)
    {
        final = nullptr;
    }

    delete temporal;
    return true;
}

// Copia el primer pedido sin quitarlo de la cola.
bool ColaPedidos::verSiguiente(Pedido& pedido) const
{
    if (estaVacia())
    {
        return false;
    }

    pedido = frente->dato;
    return true;
}

// Muestra los pedidos desde el frente hasta el final.
void ColaPedidos::mostrarPedidos() const
{
    if (estaVacia())
    {
        cout << "No hay pedidos pendientes." << endl;
        return;
    }

    NodoCola* actual = frente;
    while (actual != nullptr)
    {
        actual->dato.mostrarPedido();
        cout << endl;
        actual = actual->siguiente;
    }
}
