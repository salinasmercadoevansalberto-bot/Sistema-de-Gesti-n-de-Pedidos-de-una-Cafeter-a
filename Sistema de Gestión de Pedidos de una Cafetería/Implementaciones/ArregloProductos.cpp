#include "../Encabezados/SistemaCafeteria.h"

using namespace std;

// Crea el arreglo dinamico con capacidad inicial para cinco productos.
ArregloProductos::ArregloProductos()
{
    capacidad = 5;
    cantidad = 0;
    productos = new Producto[capacidad];
}

// Libera la memoria que se reservo para el arreglo.
ArregloProductos::~ArregloProductos()
{
    delete[] productos;
}

// Duplica la capacidad y copia los productos registrados.
void ArregloProductos::ampliarArreglo()
{
    int nuevaCapacidad = capacidad * 2;
    Producto* arregloNuevo = new Producto[nuevaCapacidad];

    for (int i = 0; i < cantidad; i++)
    {
        arregloNuevo[i] = productos[i];
    }

    delete[] productos;
    productos = arregloNuevo;
    capacidad = nuevaCapacidad;
}

// Agrega el producto si su codigo todavia no existe.
bool ArregloProductos::agregarProducto(const Producto& producto)
{
    Producto encontrado;

    if (buscarSecuencial(producto.getCodigo(), encontrado))
    {
        return false;
    }

    if (cantidad == capacidad)
    {
        ampliarArreglo();
    }

    productos[cantidad] = producto;
    cantidad++;
    return true;
}

// Reemplaza un producto si el nuevo codigo no pertenece a otro producto.
bool ArregloProductos::modificarProducto(int codigoActual, const Producto& productoNuevo)
{
    int posicion = -1;

    for (int i = 0; i < cantidad; i++)
    {
        if (productos[i].getCodigo() == codigoActual)
        {
            posicion = i;
            break;
        }
    }

    if (posicion == -1)
    {
        return false;
    }

    for (int i = 0; i < cantidad; i++)
    {
        if (i != posicion && productos[i].getCodigo() == productoNuevo.getCodigo())
        {
            return false;
        }
    }

    productos[posicion] = productoNuevo;
    return true;
}

// Muestra todos los productos guardados en el arreglo.
void ArregloProductos::mostrarProductos() const
{
    if (cantidad == 0)
    {
        cout << "No hay productos registrados." << endl;
        return;
    }

    for (int i = 0; i < cantidad; i++)
    {
        cout << endl << "Producto " << i + 1 << endl;
        productos[i].mostrarProducto();
    }
}

// Busca el codigo revisando cada producto desde el inicio.
bool ArregloProductos::buscarSecuencial(int codigo, Producto& encontrado) const
{
    for (int i = 0; i < cantidad; i++)
    {
        if (productos[i].getCodigo() == codigo)
        {
            encontrado = productos[i];
            return true;
        }
    }

    return false;
}

// Busca el codigo en un arreglo que debe estar ordenado por codigo.
bool ArregloProductos::buscarBinaria(int codigo, Producto& encontrado) const
{
    int inicio = 0;
    int final = cantidad - 1;

    while (inicio <= final)
    {
        int medio = (inicio + final) / 2;

        if (productos[medio].getCodigo() == codigo)
        {
            encontrado = productos[medio];
            return true;
        }
        else if (productos[medio].getCodigo() < codigo)
        {
            inicio = medio + 1;
        }
        else
        {
            final = medio - 1;
        }
    }

    return false;
}

// Ordena los productos por codigo con Bubble Sort.
void ArregloProductos::ordenarPorCodigo()
{
    for (int i = 0; i < cantidad - 1; i++)
    {
        for (int j = 0; j < cantidad - i - 1; j++)
        {
            if (productos[j].getCodigo() > productos[j + 1].getCodigo())
            {
                Producto temporal = productos[j];
                productos[j] = productos[j + 1];
                productos[j + 1] = temporal;
            }
        }
    }
}

// Ordena los productos por nombre con Bubble Sort.
void ArregloProductos::ordenarPorNombre()
{
    for (int i = 0; i < cantidad - 1; i++)
    {
        for (int j = 0; j < cantidad - i - 1; j++)
        {
            if (productos[j].getNombre() > productos[j + 1].getNombre())
            {
                Producto temporal = productos[j];
                productos[j] = productos[j + 1];
                productos[j + 1] = temporal;
            }
        }
    }
}

// Ordena los productos por precio con Bubble Sort.
void ArregloProductos::ordenarPorPrecio()
{
    for (int i = 0; i < cantidad - 1; i++)
    {
        for (int j = 0; j < cantidad - i - 1; j++)
        {
            if (productos[j].getPrecio() > productos[j + 1].getPrecio())
            {
                Producto temporal = productos[j];
                productos[j] = productos[j + 1];
                productos[j + 1] = temporal;
            }
        }
    }
}

// Devuelve la cantidad de productos registrados.
int ArregloProductos::getCantidad() const
{
    return cantidad;
}
