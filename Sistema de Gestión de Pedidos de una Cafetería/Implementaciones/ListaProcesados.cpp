#include "../Encabezados/SistemaCafeteria.h"

using namespace std;

// Inicia la lista sin pedidos procesados.
ListaProcesados::ListaProcesados()
{
    cabeza = nullptr;
}

// Libera todos los nodos de la lista.
ListaProcesados::~ListaProcesados()
{
    while (cabeza != nullptr)
    {
        NodoLista* temporal = cabeza;
        cabeza = cabeza->siguiente;
        delete temporal;
    }
}

// Agrega un pedido al inicio de la lista.
void ListaProcesados::agregarPedido(const Pedido& pedido)
{
    NodoLista* nuevo = new NodoLista();
    nuevo->dato = pedido;
    nuevo->siguiente = cabeza;
    cabeza = nuevo;
}

// Muestra los pedidos procesados.
void ListaProcesados::mostrarPedidos() const
{
    if (estaVacia())
    {
        cout << "No hay pedidos procesados." << endl;
        return;
    }

    NodoLista* actual = cabeza;
    while (actual != nullptr)
    {
        actual->dato.mostrarPedido();
        cout << endl;
        actual = actual->siguiente;
    }
}

// Busca un pedido por numero y copia sus datos si existe.
bool ListaProcesados::buscarPedido(int numeroPedido, Pedido& encontrado) const
{
    NodoLista* actual = cabeza;

    while (actual != nullptr)
    {
        if (actual->dato.getNumeroPedido() == numeroPedido)
        {
            encontrado = actual->dato;
            return true;
        }
        actual = actual->siguiente;
    }

    return false;
}

// Elimina de la lista el pedido que coincide con el numero.
bool ListaProcesados::eliminarPedido(int numeroPedido)
{
    NodoLista* actual = cabeza;
    NodoLista* anterior = nullptr;

    while (actual != nullptr && actual->dato.getNumeroPedido() != numeroPedido)
    {
        anterior = actual;
        actual = actual->siguiente;
    }

    if (actual == nullptr)
    {
        return false;
    }

    if (anterior == nullptr)
    {
        cabeza = actual->siguiente;
    }
    else
    {
        anterior->siguiente = actual->siguiente;
    }

    delete actual;
    return true;
}

// Indica si la lista no tiene pedidos.
bool ListaProcesados::estaVacia() const
{
    return cabeza == nullptr;
}
