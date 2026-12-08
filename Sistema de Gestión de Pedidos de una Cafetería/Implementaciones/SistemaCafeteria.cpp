#include "../Encabezados/SistemaCafeteria.h"
#include <limits>

using namespace std;

// Inicia el numero de los pedidos.
SistemaCafeteria::SistemaCafeteria()
{
    siguienteNumeroPedido = 1;
    cargarProductosIniciales();
}

// Guarda una descripcion en la pila de historial.
void SistemaCafeteria::registrarOperacion(string operacion)
{
    historial.apilar(operacion);
}

// Agrega al arreglo y al arbol los ocho productos iniciales.
void SistemaCafeteria::cargarProductosIniciales()
{
    Producto productosIniciales[8] = {
        Producto(101, "Cafe americano", "Cafe", 1200, true),
        Producto(102, "Cappuccino", "Cafe", 1800, true),
        Producto(103, "Latte", "Cafe", 1700, true),
        Producto(104, "Te", "Bebidas calientes", 1000, true),
        Producto(105, "Refresco", "Bebidas frias", 1200, true),
        Producto(106, "Sandwich", "Comidas", 2500, true),
        Producto(107, "Reposteria", "Postres", 1500, true),
        Producto(108, "Batido", "Bebidas frias", 2000, true)
    };

    for (int i = 0; i < 8; i++)
    {
        if (productos.agregarProducto(productosIniciales[i]))
        {
            arbolProductos.insertarProducto(productosIniciales[i]);
        }
    }
}

// Muestra el menu principal y envia a la opcion seleccionada.
void SistemaCafeteria::mostrarMenu()
{
    int opcion;

    do
    {
        cout << "\n===== SISTEMA DE PEDIDOS DE LA CAFETERIA =====" << endl;
        cout << "1. Administrar productos" << endl;
        cout << "2. Consultar productos organizados en el arbol" << endl;
        cout << "3. Registrar un pedido de cliente" << endl;
        cout << "4. Ver pedidos en espera" << endl;
        cout << "5. Entregar el siguiente pedido" << endl;
        cout << "6. Consultar pedidos entregados" << endl;
        cout << "7. Consultar operaciones realizadas" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (!cin)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Debe ingresar un numero." << endl;
            opcion = -1;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (opcion)
        {
        case 1:
            mostrarMenuProductos();
            break;
        case 2:
            mostrarMenuArbol();
            break;
        case 3:
            registrarPedido();
            break;
        case 4:
            verPedidosPendientes();
            break;
        case 5:
            procesarPedido();
            break;
        case 6:
            mostrarMenuConsultas();
            break;
        case 7:
            verHistorial();
            break;
        case 0:
            cout << "Saliendo del sistema." << endl;
            break;
        default:
            cout << "Opcion invalida. Intente nuevamente." << endl;
            break;
        }
    } while (opcion != 0);
}

// Muestra las opciones para administrar productos.
void SistemaCafeteria::mostrarMenuProductos()
{
    int opcion;

    do
    {
        cout << "\n===== ADMINISTRACION DE PRODUCTOS =====" << endl;
        cout << "1. Agregar un producto" << endl;
        cout << "2. Ver productos registrados" << endl;
        cout << "3. Ordenar productos por codigo, nombre o precio" << endl;
        cout << "4. Modificar los datos de un producto" << endl;
        cout << "5. Buscar un producto por codigo" << endl;
        cout << "0. Regresar al menu principal" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (!cin)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (opcion)
        {
        case 1:
            registrarProducto();
            break;
        case 2:
            listarProductos();
            break;
        case 3:
            ordenarProductos();
            break;
        case 4:
            modificarProducto();
            break;
        case 5:
            buscarProducto();
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida." << endl;
            break;
        }
    } while (opcion != 0);
}

// Pide los datos y agrega el producto al arreglo y al arbol.
void SistemaCafeteria::registrarProducto()
{
    int codigo;
    string nombre;
    string categoria;
    double precio;
    int disponibilidad;

    cout << "Ingrese el codigo del producto: ";
    cin >> codigo;
    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "El codigo debe ser un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (codigo <= 0)
    {
        cout << "El codigo debe ser mayor que cero." << endl;
        return;
    }

    cout << "Ingrese el nombre del producto: ";
    getline(cin, nombre);
    cout << "Ingrese la categoria: ";
    getline(cin, categoria);

    cout << "Ingrese el precio: ";
    cin >> precio;
    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "El precio debe ser un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (precio < 0)
    {
        cout << "El precio no puede ser negativo." << endl;
        return;
    }

    cout << "Disponible (1 = Si, 0 = No): ";
    cin >> disponibilidad;
    if (!cin || (disponibilidad != 0 && disponibilidad != 1))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese 1 para disponible o 0 para no disponible." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Producto producto(codigo, nombre, categoria, precio, disponibilidad == 1);

    if (productos.agregarProducto(producto))
    {
        arbolProductos.insertarProducto(producto);
        registrarOperacion("Se registro el producto " + nombre + ".");
        cout << "Producto registrado correctamente." << endl;
    }
    else
    {
        cout << "Ya existe un producto con ese codigo." << endl;
    }
}

// Pide nuevos datos y actualiza el producto en el arreglo y en el arbol.
void SistemaCafeteria::modificarProducto()
{
    int codigoActual;
    Producto productoActual;

    cout << "Ingrese el codigo del producto que desea modificar: ";
    cin >> codigoActual;
    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "El codigo debe ser un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (!productos.buscarSecuencial(codigoActual, productoActual))
    {
        cout << "No existe un producto con ese codigo." << endl;
        return;
    }

    cout << "Datos actuales del producto:" << endl;
    productoActual.mostrarProducto();

    int codigoNuevo;
    string nombreNuevo;
    string categoriaNueva;
    double precioNuevo;
    int disponibilidadNueva;

    cout << "Ingrese el nuevo codigo: ";
    cin >> codigoNuevo;
    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "El codigo debe ser un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (codigoNuevo <= 0)
    {
        cout << "El codigo debe ser mayor que cero." << endl;
        return;
    }

    cout << "Ingrese el nuevo nombre: ";
    getline(cin, nombreNuevo);
    cout << "Ingrese la nueva categoria: ";
    getline(cin, categoriaNueva);

    cout << "Ingrese el nuevo precio: ";
    cin >> precioNuevo;
    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "El precio debe ser un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (precioNuevo < 0)
    {
        cout << "El precio no puede ser negativo." << endl;
        return;
    }

    cout << "Disponible (1 = Si, 0 = No): ";
    cin >> disponibilidadNueva;
    if (!cin || (disponibilidadNueva != 0 && disponibilidadNueva != 1))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese 1 para disponible o 0 para no disponible." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Producto productoNuevo(codigoNuevo, nombreNuevo, categoriaNueva,
        precioNuevo, disponibilidadNueva == 1);

    if (!productos.modificarProducto(codigoActual, productoNuevo))
    {
        cout << "No se pudo modificar. El codigo nuevo ya esta registrado." << endl;
        return;
    }

    if (!arbolProductos.modificarProducto(codigoActual, productoNuevo))
    {
        // Restaura el producto en el arreglo si no se pudo actualizar el arbol.
        productos.modificarProducto(codigoNuevo, productoActual);
        cout << "No se pudo actualizar el arbol de productos." << endl;
        return;
    }

    cout << "Producto modificado correctamente." << endl;
    registrarOperacion("Se modifico el producto " + productoActual.getNombre() + ".");
}

// Muestra los productos guardados en el arreglo.
void SistemaCafeteria::listarProductos()
{
    productos.mostrarProductos();
}

// Permite elegir el criterio para ordenar los productos.
void SistemaCafeteria::ordenarProductos()
{
    int opcion;
    cout << "\nElija como desea ordenar los productos:" << endl;
    cout << "1. Codigo" << endl;
    cout << "2. Nombre" << endl;
    cout << "3. Precio" << endl;
    cout << "Seleccione una opcion: ";
    cin >> opcion;

    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Debe ingresar un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (opcion)
    {
    case 1:
        productos.ordenarPorCodigo();
        cout << "Productos ordenados por codigo." << endl;
        registrarOperacion("Se ordenaron los productos por codigo.");
        break;
    case 2:
        productos.ordenarPorNombre();
        cout << "Productos ordenados por nombre." << endl;
        registrarOperacion("Se ordenaron los productos por nombre.");
        break;
    case 3:
        productos.ordenarPorPrecio();
        cout << "Productos ordenados por precio." << endl;
        registrarOperacion("Se ordenaron los productos por precio.");
        break;
    default:
        cout << "Opcion invalida." << endl;
        break;
    }
}

// Busca un producto con el metodo secuencial o binario.
void SistemaCafeteria::buscarProducto()
{
    int tipoBusqueda;
    int codigo;
    Producto encontrado;

    cout << "\nElija como desea buscar el producto:" << endl;
    cout << "1. Revisar los productos uno por uno (busqueda secuencial)" << endl;
    cout << "2. Buscar por mitades usando el codigo (busqueda binaria)" << endl;
    cout << "Seleccione una opcion: ";
    cin >> tipoBusqueda;

    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Debe ingresar un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (tipoBusqueda != 1 && tipoBusqueda != 2)
    {
        cout << "Opcion invalida." << endl;
        return;
    }

    cout << "Ingrese el codigo del producto: ";
    cin >> codigo;
    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "El codigo debe ser un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    bool encontradoProducto;
    if (tipoBusqueda == 1)
    {
        encontradoProducto = productos.buscarSecuencial(codigo, encontrado);
    }
    else
    {
        productos.ordenarPorCodigo();
        encontradoProducto = productos.buscarBinaria(codigo, encontrado);
    }

    if (encontradoProducto)
    {
        cout << "Producto encontrado:" << endl;
        encontrado.mostrarProducto();
    }
    else
    {
        cout << "No se encontro un producto con ese codigo." << endl;
    }
}

// Permite recorrer o buscar productos en el arbol.
void SistemaCafeteria::mostrarMenuArbol()
{
    int opcion;

    do
    {
        cout << "\n===== CONSULTA DE PRODUCTOS =====" << endl;
        cout << "1. Mostrar productos de menor a mayor codigo (inorden)" << endl;
        cout << "2. Mostrar primero la raiz del arbol (preorden)" << endl;
        cout << "3. Mostrar la raiz despues de sus hijos (postorden)" << endl;
        cout << "4. Buscar un producto por codigo" << endl;
        cout << "0. Regresar al menu principal" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (!cin)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (opcion)
        {
        case 1:
            arbolProductos.mostrarInorden();
            break;
        case 2:
            arbolProductos.mostrarPreorden();
            break;
        case 3:
            arbolProductos.mostrarPostorden();
            break;
        case 4:
        {
            int codigo;
            Producto encontrado;
            cout << "Ingrese el codigo del producto: ";
            cin >> codigo;
            if (!cin)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "El codigo debe ser un numero." << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (arbolProductos.buscarProducto(codigo, encontrado))
            {
                encontrado.mostrarProducto();
            }
            else
            {
                cout << "No se encontro un producto con ese codigo." << endl;
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Opcion invalida." << endl;
            break;
        }
    } while (opcion != 0);
}

// Crea un pedido para un producto existente y disponible.
void SistemaCafeteria::registrarPedido()
{
    string nombreCliente;
    int codigoProducto;
    int cantidad;
    Producto producto;

    cout << "Ingrese el nombre de quien realiza el pedido: ";
    getline(cin, nombreCliente);
    cout << "Ingrese el codigo del producto: ";
    cin >> codigoProducto;
    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "El codigo debe ser un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (!productos.buscarSecuencial(codigoProducto, producto))
    {
        cout << "No existe un producto con ese codigo." << endl;
        return;
    }

    if (!producto.getDisponible())
    {
        cout << "El producto no esta disponible." << endl;
        return;
    }

    cout << "Cuantas unidades desea pedir: ";
    cin >> cantidad;
    if (!cin)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "La cantidad debe ser un numero." << endl;
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (cantidad <= 0)
    {
        cout << "La cantidad debe ser mayor que cero." << endl;
        return;
    }

    Pedido pedido(siguienteNumeroPedido, nombreCliente, codigoProducto,
        producto.getNombre(), cantidad, producto.getPrecio());
    colaPedidos.encolar(pedido);
    cout << "Pedido registrado. Numero de pedido: " << siguienteNumeroPedido << endl;
    registrarOperacion("Se registro el pedido " + to_string(siguienteNumeroPedido) + ".");
    siguienteNumeroPedido++;
}

// Muestra los pedidos que esperan en la cola.
void SistemaCafeteria::verPedidosPendientes()
{
    colaPedidos.mostrarPedidos();
}

// Entrega el primer pedido pendiente y lo guarda como procesado.
void SistemaCafeteria::procesarPedido()
{
    Pedido pedido;

    if (!colaPedidos.verSiguiente(pedido))
    {
        cout << "No hay pedidos pendientes para procesar." << endl;
        return;
    }

    cout << "Pedido que se va a procesar:" << endl;
    pedido.mostrarPedido();
    colaPedidos.desencolar(pedido);
    pedido.setEstado("Entregado");
    listaProcesados.agregarPedido(pedido);
    cout << "Pedido marcado como entregado y guardado en la lista de pedidos." << endl;
    registrarOperacion("Se proceso el pedido " + to_string(pedido.getNumeroPedido()) + ".");
}

// Abre las consultas de pedidos procesados.
void SistemaCafeteria::mostrarMenuConsultas()
{
    consultarPedidos();
}

// Permite mostrar, buscar o eliminar pedidos procesados.
void SistemaCafeteria::consultarPedidos()
{
    int opcion;

    do
    {
        cout << "\n===== PEDIDOS ENTREGADOS =====" << endl;
        cout << "1. Ver todos los pedidos entregados" << endl;
        cout << "2. Buscar un pedido por su numero" << endl;
        cout << "3. Eliminar un pedido de la lista" << endl;
        cout << "0. Regresar al menu principal" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (!cin)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (opcion)
        {
        case 1:
            listaProcesados.mostrarPedidos();
            break;
        case 2:
        {
            int numeroPedido;
            Pedido pedido;
            cout << "Ingrese el numero de pedido: ";
            cin >> numeroPedido;
            if (!cin)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "El numero de pedido debe ser un numero." << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (listaProcesados.buscarPedido(numeroPedido, pedido))
            {
                pedido.mostrarPedido();
            }
            else
            {
                cout << "No se encontro ese pedido." << endl;
            }
            break;
        }
        case 3:
        {
            int numeroPedido;
            cout << "Ingrese el numero de pedido que desea eliminar: ";
            cin >> numeroPedido;
            if (!cin)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "El numero de pedido debe ser un numero." << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (listaProcesados.eliminarPedido(numeroPedido))
            {
                cout << "Pedido eliminado." << endl;
                registrarOperacion("Se elimino el pedido procesado " + to_string(numeroPedido) + ".");
            }
            else
            {
                cout << "No se encontro ese pedido." << endl;
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Opcion invalida." << endl;
            break;
        }
    } while (opcion != 0);
}

// Muestra las operaciones registradas en la pila.
void SistemaCafeteria::verHistorial()
{
    historial.mostrarHistorial();
}
