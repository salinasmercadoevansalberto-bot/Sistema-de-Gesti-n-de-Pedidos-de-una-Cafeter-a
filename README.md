Sistema de Gestión de Pedidos de una Cafetería

Aplicación de consola en C++ para administrar el catálogo de productos y el flujo de pedidos de una cafetería. Todas las estructuras de datos están implementadas desde cero (sin vector, queue, stack, list ni map de la STL), con memoria dinámica y liberación en los destructores.

Características
Catálogo de productos con código, nombre, categoría, precio y disponibilidad.
Ordenamiento de productos por código, nombre o precio.
Búsqueda por código, de forma secuencial o binaria.
Consulta en árbol binario de búsqueda con recorridos inorden, preorden y postorden.
Registro de pedidos que entran a una cola y se entregan en orden de llegada (FIFO).
Pedidos entregados: consulta, búsqueda por número y eliminación.
Historial de operaciones que muestra primero la más reciente (LIFO).
Validación de entradas: no se aceptan letras donde se espera un número, códigos o cantidades menores o iguales a cero, ni precios negativos.
Estructuras de datos utilizadas
Estructura	Clase	Uso en el sistema
Arreglo dinámico	ArregloProductos	Almacena el catálogo. Inicia con capacidad 5 y la duplica al llenarse.
Árbol binario de búsqueda	ArbolProductos	Organiza los productos por código para consultarlos en distintos recorridos.
Cola (FIFO)	ColaPedidos	Pedidos pendientes; se atiende primero al que llegó primero.
Lista enlazada simple	ListaProcesados	Pedidos ya entregados; permite buscar y eliminar.
Pila (LIFO)	Historial	Registro de operaciones realizadas.
Algoritmos
Algoritmo	Dónde se usa	Complejidad
Bubble Sort	Ordenar por código, nombre o precio	O(n²)
Búsqueda secuencial	Buscar producto en el arreglo y validar códigos repetidos	O(n)
Búsqueda binaria	Buscar producto por código (ordena primero por código)	O(log n)
Inserción y búsqueda recursivas en el árbol	Consulta por código	O(log n) en promedio, O(n) en el peor caso (el árbol no se autobalancea)
Estructura del proyecto
Sistema de Gestión de Pedidos de una Cafetería/
├── Encabezados/
│   └── SistemaCafeteria.h        # Declaración de todas las clases y nodos
├── Implementaciones/
│   ├── Producto.cpp
│   ├── Pedido.cpp
│   ├── ArregloProductos.cpp
│   ├── ArbolProductos.cpp
│   ├── ColaPedidos.cpp
│   ├── ListaProcesados.cpp
│   ├── Historial.cpp
│   └── SistemaCafeteria.cpp      # Menús y coordinación del sistema
└── Principal/
    └── Main.cpp                  # Punto de entrada
Clases principales
Producto: datos de un producto del catálogo.
Pedido: datos del pedido (cliente, producto, cantidad, precio unitario, total y estado). Guarda el nombre y el precio del producto al momento de crearlo, así que cambios posteriores no lo alteran.
SistemaCafeteria: controla los menús y conecta todas las estructuras.
Requisitos
Windows con Visual Studio (proyecto configurado con el conjunto de herramientas v145).
Carga de trabajo Desarrollo para escritorio con C++.
Cómo ejecutarlo
Clona el repositorio:
bash
git clone https://github.com/salinasmercadoevansalberto-bot/Sistema-de-Gesti-n-de-Pedidos-de-una-Cafeter-a.git
Abre el archivo de solución Sistema de Gestión de Pedidos de una Cafetería.slnx con Visual Studio.
Selecciona la configuración Debug y la plataforma x64.
Compila y ejecuta con Ctrl + F5.
Uso del sistema

Al iniciar, el sistema carga 8 productos predeterminados:

Código	Producto	Categoría	Precio
101	Café americano	Café	1200
102	Cappuccino	Café	1800
103	Latte	Café	1700
104	Té	Bebidas calientes	1000
105	Refresco	Bebidas frías	1200
106	Sándwich	Comidas	2500
107	Repostería	Postres	1500
108	Batido	Bebidas frías	2000
Menú principal
===== SISTEMA DE PEDIDOS DE LA CAFETERIA =====
1. Administrar productos
2. Consultar productos organizados en el arbol
3. Registrar un pedido de cliente
4. Ver pedidos en espera
5. Entregar el siguiente pedido
6. Consultar pedidos entregados
7. Consultar operaciones realizadas
0. Salir
Opción	Submenú / acción
1. Administrar productos	Agregar producto · Ver productos · Ordenar por código, nombre o precio · Buscar por código (secuencial o binaria)
2. Árbol de productos	Inorden (menor a mayor código) · Preorden · Postorden · Buscar por código
3. Registrar pedido	Pide cliente, código de producto y cantidad. Solo acepta productos existentes y disponibles.
4. Ver pedidos en espera	Muestra la cola desde el frente hasta el final.
5. Entregar siguiente pedido	Saca el primer pedido de la cola, lo marca como Entregado y lo pasa a la lista de procesados.
6. Pedidos entregados	Ver todos · Buscar por número · Eliminar de la lista
7. Operaciones realizadas	Historial de la más reciente a la más antigua.
Ejemplo de flujo
Opción 3 → cliente Ana, producto 102, cantidad 2 → Pedido registrado. Número de pedido: 1.
Opción 4 → se ve el pedido 1 en estado Pendiente, con total 3600.
Opción 5 → el pedido pasa a Entregado.
Opción 6 → 2 → buscar el pedido 1 entre los entregados.
Opción 7 → se ven las operaciones, la más reciente primero.
Notas y limitaciones
Los datos viven solo en memoria: al cerrar el programa se pierden (no hay archivos ni base de datos).
Los códigos de producto son únicos; si se intenta registrar uno repetido, el sistema lo rechaza.
No hay opción para editar o eliminar productos del catálogo.
La búsqueda binaria reordena el arreglo por código antes de buscar, porque la necesita ordenado.
Los precios se muestran con el símbolo $ y dos decimales, tal como los imprime el programa.
El árbol de búsqueda no se balancea; si los códigos se insertan ya ordenados, se comporta como una lista.
Autores

Samuel Rojas Y Evans Salinas
