#include "../Encabezados/SistemaCafeteria.h"
#include <iomanip>

using namespace std;

// Inicializa un producto sin datos.
Producto::Producto()
{
    codigo = 0;
    precio = 0;
    disponible = false;
}

// Guarda los datos recibidos para un producto.
Producto::Producto(int _codigo, string _nombre, string _categoria,
    double _precio, bool _disponible)
{
    codigo = _codigo;
    nombre = _nombre;
    categoria = _categoria;
    precio = _precio;
    disponible = _disponible;
}

// Devuelve el codigo del producto.
int Producto::getCodigo() const { return codigo; }
// Devuelve el nombre del producto.
string Producto::getNombre() const { return nombre; }
// Devuelve la categoria del producto.
string Producto::getCategoria() const { return categoria; }
// Devuelve el precio del producto.
double Producto::getPrecio() const { return precio; }
// Indica si el producto esta disponible.
bool Producto::getDisponible() const { return disponible; }

// Cambia el codigo del producto.
void Producto::setCodigo(int _codigo) { codigo = _codigo; }
// Cambia el nombre del producto.
void Producto::setNombre(string _nombre) { nombre = _nombre; }
// Cambia la categoria del producto.
void Producto::setCategoria(string _categoria) { categoria = _categoria; }
// Cambia el precio del producto.
void Producto::setPrecio(double _precio) { precio = _precio; }
// Cambia la disponibilidad del producto.
void Producto::setDisponible(bool _disponible) { disponible = _disponible; }

// Muestra los datos del producto.
void Producto::mostrarProducto() const
{
    cout << "Codigo: " << codigo << endl;
    cout << "Nombre: " << nombre << endl;
    cout << "Categoria: " << categoria << endl;
    cout << "Precio: $" << fixed << setprecision(2) << precio << endl;
    cout << "Disponible: " << (disponible ? "Si" : "No") << endl;
}
