#include "../Encabezados/SistemaCafeteria.h"
#include <iomanip>

using namespace std;

// Inicializa un pedido vacio con estado pendiente.
Pedido::Pedido()
{
    numeroPedido = 0;
    codigoProducto = 0;
    cantidad = 0;
    precioUnitario = 0;
    total = 0;
    estado = "Pendiente";
}

// Guarda los datos del pedido y calcula su total.
Pedido::Pedido(int _numeroPedido, string _nombreCliente, int _codigoProducto,
    string _nombreProducto, int _cantidad, double _precioUnitario)
{
    numeroPedido = _numeroPedido;
    nombreCliente = _nombreCliente;
    codigoProducto = _codigoProducto;
    nombreProducto = _nombreProducto;
    cantidad = _cantidad;
    precioUnitario = _precioUnitario;
    estado = "Pendiente";
    calcularTotal();
}

// Devuelve el numero del pedido.
int Pedido::getNumeroPedido() const { return numeroPedido; }
// Devuelve el nombre del cliente.
string Pedido::getNombreCliente() const { return nombreCliente; }
// Devuelve el codigo del producto solicitado.
int Pedido::getCodigoProducto() const { return codigoProducto; }
// Devuelve el nombre del producto solicitado.
string Pedido::getNombreProducto() const { return nombreProducto; }
// Devuelve la cantidad solicitada.
int Pedido::getCantidad() const { return cantidad; }
// Devuelve el precio de una unidad.
double Pedido::getPrecioUnitario() const { return precioUnitario; }
// Devuelve el total del pedido.
double Pedido::getTotal() const { return total; }
// Devuelve el estado actual del pedido.
string Pedido::getEstado() const { return estado; }

// Cambia el estado del pedido.
void Pedido::setEstado(string _estado) { estado = _estado; }

// Calcula el total multiplicando cantidad por precio unitario.
void Pedido::calcularTotal()
{
    total = cantidad * precioUnitario;
}

// Muestra todos los datos del pedido.
void Pedido::mostrarPedido() const
{
    cout << "Numero de pedido: " << numeroPedido << endl;
    cout << "Cliente: " << nombreCliente << endl;
    cout << "Producto: " << nombreProducto << endl;
    cout << "Codigo del producto: " << codigoProducto << endl;
    cout << "Cantidad: " << cantidad << endl;
    cout << "Precio unitario: $" << fixed << setprecision(2) << precioUnitario << endl;
    cout << "Total: $" << fixed << setprecision(2) << total << endl;
    cout << "Estado: " << estado << endl;
}
