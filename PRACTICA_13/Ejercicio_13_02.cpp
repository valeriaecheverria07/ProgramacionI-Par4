// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 23/11/2026
// Numero de ejercicio: 2

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Producto
{
    int codigo;
    char nombre[40];
    int cantidadInicial;
    float precio;
};

void Menu();
bool BuscarProducto(int codigo, Producto &producto);
int CantidadVendida(int codigo);
void AdicionarProducto();
void ListadoProductos();
void BuscarPorCodigo();
void ModificarProducto();
void AdicionarVenta();

int main()
{
    Menu();
    return 0;
}

bool BuscarProducto(int codigo, Producto &producto)
{
    ifstream archivo("PRODUCTOS.BIN", ios::binary);
    Producto datos;
    bool encontrado = false;

    while (archivo.read((char*)&datos, sizeof(Producto)))
    {
        if (datos.codigo == codigo)
        {
            producto = datos;
            encontrado = true;
        }
    }

    archivo.close();
    return encontrado;
}

int CantidadVendida(int codigo)
{
    ifstream archivo("VENTAS.txt");

    string ci, cliente;
    int codigoVenta, cantidad;
    int total = 0;
    char separador;

    while (getline(archivo, ci, ';'))
    {
        getline(archivo, cliente, ';');

        archivo >> codigoVenta >> separador >> cantidad;
        archivo.ignore(1000, '\n');

        if (codigoVenta == codigo)
        {
            total = total + cantidad;
        }
    }

    archivo.close();
    return total;
}

void AdicionarProducto()
{
    Producto producto = {};
    Producto encontrado;

    cout << "\nCodigo del producto: ";
    cin >> producto.codigo;

    if (BuscarProducto(producto.codigo, encontrado))
    {
        cout << "Ese codigo ya existe." << endl;
    }
    else
    {
        cout << "Nombre del producto: ";
        cin >> ws;
        cin.getline(producto.nombre, 40);

        cout << "Cantidad inicial: ";
        cin >> producto.cantidadInicial;

        cout << "Precio unitario: ";
        cin >> producto.precio;

        if (producto.cantidadInicial > 0 && producto.precio > 0)
        {
            ofstream archivo("PRODUCTOS.BIN", ios::binary | ios::app);

            if (archivo.good())
            {
                archivo.write((char*)&producto, sizeof(Producto));
                cout << "Producto guardado correctamente." << endl;
            }
            else
            {
                cout << "No se pudo guardar el producto." << endl;
            }

            archivo.close();
        }
        else
        {
            cout << "Cantidad o precio incorrecto." << endl;
        }
    }
}

void ListadoProductos()
{
    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    Producto producto;
    int vendidos;
    float total;
    bool hayProductos = false;

    cout << "\n===== LISTADO DE PRODUCTOS =====" << endl;

    cout << left << setw(8) << "CODIGO"
         << setw(22) << "NOMBRE"
         << setw(15) << "CANT. INICIAL"
         << setw(10) << "PRECIO"
         << setw(12) << "VENDIDOS"
         << "TOTAL" << endl;

    while (archivo.read((char*)&producto, sizeof(Producto)))
    {
        hayProductos = true;

        vendidos = CantidadVendida(producto.codigo);
        total = vendidos * producto.precio;

        cout << left << setw(8) << producto.codigo
             << setw(22) << producto.nombre
             << setw(15) << producto.cantidadInicial
             << setw(10) << fixed << setprecision(2) << producto.precio
             << setw(12) << vendidos
             << total << endl;
    }

    if (hayProductos == false)
    {
        cout << "No hay productos registrados." << endl;
    }

    archivo.close();
}

void BuscarPorCodigo()
{
    int codigo;
    Producto producto;

    cout << "\nCodigo a buscar: ";
    cin >> codigo;

    if (BuscarProducto(codigo, producto))
    {
        cout << "Nombre: " << producto.nombre << endl;
        cout << "Cantidad inicial: " << producto.cantidadInicial << endl;
        cout << "Precio: " << producto.precio << endl;
        cout << "Cantidad vendida: "
             << CantidadVendida(codigo) << endl;
    }
    else
    {
        cout << "El producto no existe." << endl;
    }
}

void ModificarProducto()
{
    int codigo;
    Producto producto;
    bool encontrado = false;

    cout << "\nCodigo del producto a modificar: ";
    cin >> codigo;

    fstream archivo("PRODUCTOS.BIN",
                   ios::in | ios::out | ios::binary);

    while (archivo.read((char*)&producto, sizeof(Producto))
           && encontrado == false)
    {
        if (producto.codigo == codigo)
        {
            encontrado = true;

            streampos posicion = archivo.tellg();

            cout << "Nuevo nombre: ";
            cin >> ws;
            cin.getline(producto.nombre, 40);

            cout << "Nueva cantidad inicial: ";
            cin >> producto.cantidadInicial;

            cout << "Nuevo precio unitario: ";
            cin >> producto.precio;

            if (producto.cantidadInicial >= CantidadVendida(codigo)
                && producto.cantidadInicial > 0
                && producto.precio > 0)
            {
                archivo.seekp(posicion - (streamoff)sizeof(Producto));

                archivo.write((char*)&producto, sizeof(Producto));

                cout << "Producto modificado correctamente." << endl;
            }
            else
            {
                cout << "Datos incorrectos o cantidad menor a lo vendido." << endl;
            }
        }
    }

    if (encontrado == false)
    {
        cout << "El producto no existe." << endl;
    }

    archivo.close();
}

void AdicionarVenta()
{
    int codigo, cantidad;
    Producto producto;

    char ci[20];
    char cliente[50];

    cout << "\nCodigo del producto vendido: ";
    cin >> codigo;

    if (BuscarProducto(codigo, producto))
    {
        cout << "Cantidad vendida: ";
        cin >> cantidad;

        if (cantidad > 0 &&
            cantidad <= producto.cantidadInicial - CantidadVendida(codigo))
        {
            cout << "CI del cliente: ";
            cin >> ws;
            cin.getline(ci, 20);

            cout << "Nombre del cliente: ";
            cin.getline(cliente, 50);

            ofstream archivo("VENTAS.txt", ios::app);

            if (archivo.good())
            {
                archivo << ci << "; "
                        << cliente << "; "
                        << codigo << "; "
                        << cantidad << endl;

                cout << "Venta registrada correctamente." << endl;
            }
            else
            {
                cout << "No se pudo guardar la venta." << endl;
            }

            archivo.close();
        }
        else
        {
            cout << "Cantidad incorrecta o stock insuficiente." << endl;
        }
    }
    else
    {
        cout << "El producto no existe." << endl;
    }
}

void Menu()
{
    int opcion;

    do
    {
        cout << "\n===== FARMACIA CHAVEZ =====" << endl;
        cout << "1. Adicionar Producto" << endl;
        cout << "2. Listado de Productos" << endl;
        cout << "3. Buscar producto por codigo" << endl;
        cout << "4. Modificar un producto" << endl;
        cout << "5. Adicionar ventas del producto" << endl;
        cout << "0. Salir" << endl;

        cout << "\nIngrese una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
            case 1:
                AdicionarProducto();
                break;

            case 2:
                ListadoProductos();
                break;

            case 3:
                BuscarPorCodigo();
                break;

            case 4:
                ModificarProducto();
                break;

            case 5:
                AdicionarVenta();
                break;

            case 0:
                cout << "Saliendo del programa." << endl;
                break;

            default:
                cout << "Opcion no valida." << endl;
                break;
        }

    } while (opcion != 0);
}