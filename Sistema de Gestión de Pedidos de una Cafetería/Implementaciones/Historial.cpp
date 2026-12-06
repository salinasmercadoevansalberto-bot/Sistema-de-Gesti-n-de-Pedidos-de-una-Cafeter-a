#include "../Encabezados/SistemaCafeteria.h"

using namespace std;

// Inicia la pila de historial vacia.
Historial::Historial()
{
    cima = nullptr;
}

// Libera todos los nodos del historial.
Historial::~Historial()
{
    while (cima != nullptr)
    {
        NodoHistorial* temporal = cima;
        cima = cima->siguiente;
        delete temporal;
    }
}

// Indica si no hay operaciones registradas.
bool Historial::estaVacia() const
{
    return cima == nullptr;
}

// Agrega una operacion en la cima de la pila.
void Historial::apilar(string operacion)
{
    NodoHistorial* nuevo = new NodoHistorial();
    nuevo->operacion = operacion;
    nuevo->siguiente = cima;
    cima = nuevo;
}

// Retira la operacion de la cima y la devuelve.
bool Historial::desapilar(string& operacion)
{
    if (estaVacia())
    {
        return false;
    }

    NodoHistorial* temporal = cima;
    operacion = cima->operacion;
    cima = cima->siguiente;
    delete temporal;
    return true;
}

// Muestra las operaciones desde la mas reciente.
void Historial::mostrarHistorial() const
{
    if (estaVacia())
    {
        cout << "El historial esta vacio." << endl;
        return;
    }

    NodoHistorial* actual = cima;
    while (actual != nullptr)
    {
        cout << actual->operacion << endl;
        actual = actual->siguiente;
    }
}
