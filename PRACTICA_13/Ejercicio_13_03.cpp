// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 23/11/2026
// Numero de ejercicio: 3

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstring>

using namespace std;

struct Pizza
{
    int codigo;
    char nombre[40];
    char tipo[20];
    char tamano[20];
    float precio;
    bool eliminado;
};

void Menu();
bool ExisteCodigo(int codigo);
bool BuscarPizza(int codigo, Pizza &pizza);
int CantidadVendida(int codigo, char tamano[]);
void AdicionarPizza();
void ListadoPizzas();
void ModificarPrecio();
void EliminarPizza();
void AdicionarVenta();

int main()
{
    Menu();
    return 0;
}

bool ExisteCodigo(int codigo)
{
    ifstream archivo("PRODUCTO.BIN", ios::binary);
    Pizza pizza;
    bool existe = false;

    while (archivo.read((char*)&pizza, sizeof(Pizza)))
    {
        if (pizza.codigo == codigo)
        {
            existe = true;
        }
    }

    archivo.close();
    return existe;
}

bool BuscarPizza(int codigo, Pizza &pizza)
{
    ifstream archivo("PRODUCTO.BIN", ios::binary);
    Pizza datos;
    bool encontrado = false;

    while (archivo.read((char*)&datos, sizeof(Pizza)))
    {
        if (datos.codigo == codigo && datos.eliminado == false)
        {
            pizza = datos;
            encontrado = true;
        }
    }

    archivo.close();
    return encontrado;
}

int CantidadVendida(int codigo, char tamano[])
{
    ifstream archivo("VENTAS.TXT");

    string carnet;
    string tamanoVenta;
    int codigoVenta, cantidad;
    int total = 0;
    char separador;

    while (getline(archivo, carnet, ';'))
    {
        archivo >> codigoVenta >> separador;
        getline(archivo, tamanoVenta, ';');
        archivo >> cantidad;
        archivo.ignore(1000, '\n');

        if (codigoVenta == codigo && tamanoVenta == tamano)
        {
            total = total + cantidad;
        }
    }

    archivo.close();
    return total;
}

void AdicionarPizza()
{
    Pizza pizza = {};
    float precioBase;

    cout << "\nCodigo: ";
    cin >> pizza.codigo;

    if (ExisteCodigo(pizza.codigo))
    {
        cout << "Este codigo ya existe." << endl;
    }
    else
    {
        cout << "Nombre: ";
        cin >> ws;
        cin.getline(pizza.nombre, 40);

        cout << "Tipo (TRADICIONAL o ESPECIAL): ";
        cin.getline(pizza.tipo, 20);

        cout << "Tamano (XS, MEDIANA, GRANDE, FAMILIAR, INTERMINABLE): ";
        cin.getline(pizza.tamano, 20);

        if ((strcmp(pizza.tipo, "TRADICIONAL") == 0 ||
             strcmp(pizza.tipo, "ESPECIAL") == 0) &&
            (strcmp(pizza.tamano, "XS") == 0 ||
             strcmp(pizza.tamano, "MEDIANA") == 0 ||
             strcmp(pizza.tamano, "GRANDE") == 0 ||
             strcmp(pizza.tamano, "FAMILIAR") == 0 ||
             strcmp(pizza.tamano, "INTERMINABLE") == 0))
        {
            cout << "Precio base de pizza tradicional: ";
            cin >> precioBase;

            if (precioBase > 0)
            {
                pizza.precio = precioBase;

                if (strcmp(pizza.tipo, "ESPECIAL") == 0)
                {
                    pizza.precio = precioBase * 1.10;
                }

                pizza.eliminado = false;

                ofstream archivo("PRODUCTO.BIN",
                                 ios::binary | ios::app);

                if (archivo.good())
                {
                    archivo.write((char*)&pizza, sizeof(Pizza));

                    cout << "Pizza registrada. Precio final: Bs "
                         << fixed << setprecision(2)
                         << pizza.precio << endl;
                }
                else
                {
                    cout << "No se pudo guardar la pizza." << endl;
                }

                archivo.close();
            }
            else
            {
                cout << "El precio debe ser mayor a cero." << endl;
            }
        }
        else
        {
            cout << "Tipo o tamano no valido. Use MAYUSCULAS." << endl;
        }
    }
}

void ListadoPizzas()
{
    ifstream archivo("PRODUCTO.BIN", ios::binary);

    Pizza pizza;
    int cantidad;
    float total;
    bool hayPizzas = false;

    cout << "\n===== LISTADO DE PIZZAS =====" << endl;

    cout << left << setw(8) << "CODIGO"
         << setw(18) << "NOMBRE"
         << setw(15) << "TIPO"
         << setw(16) << "TAMANO"
         << setw(10) << "PRECIO"
         << setw(11) << "CANTIDAD"
         << "TOTAL" << endl;

    while (archivo.read((char*)&pizza, sizeof(Pizza)))
    {
        if (pizza.eliminado == false)
        {
            hayPizzas = true;

            cantidad = CantidadVendida(pizza.codigo, pizza.tamano);
            total = cantidad * pizza.precio;

            cout << left << setw(8) << pizza.codigo
                 << setw(18) << pizza.nombre
                 << setw(15) << pizza.tipo
                 << setw(16) << pizza.tamano
                 << setw(10) << fixed << setprecision(2)
                 << pizza.precio
                 << setw(11) << cantidad
                 << fixed << setprecision(2)
                 << total << endl;
        }
    }

    if (hayPizzas == false)
    {
        cout << "No hay pizzas registradas." << endl;
    }

    archivo.close();
}

void ModificarPrecio()
{
    int codigo;
    float precioBase;
    bool encontrado = false;
    Pizza pizza;

    cout << "\nCodigo de pizza a modificar: ";
    cin >> codigo;

    fstream archivo("PRODUCTO.BIN",
                   ios::in | ios::out | ios::binary);

    while (archivo.read((char*)&pizza, sizeof(Pizza))
           && encontrado == false)
    {
        if (pizza.codigo == codigo && pizza.eliminado == false)
        {
            encontrado = true;

            streampos posicion = archivo.tellg();

            cout << "Nuevo precio base de tradicional: ";
            cin >> precioBase;

            if (precioBase > 0)
            {
                pizza.precio = precioBase;

                if (strcmp(pizza.tipo, "ESPECIAL") == 0)
                {
                    pizza.precio = precioBase * 1.10;
                }

                archivo.seekp(posicion - (streamoff)sizeof(Pizza));

                archivo.write((char*)&pizza, sizeof(Pizza));

                cout << "Precio modificado. Precio final: Bs "
                     << fixed << setprecision(2)
                     << pizza.precio << endl;
            }
            else
            {
                cout << "El precio debe ser mayor a cero." << endl;
            }
        }
    }

    if (encontrado == false)
    {
        cout << "La pizza no existe." << endl;
    }

    archivo.close();
}

void EliminarPizza()
{
    int codigo;
    bool encontrado = false;
    Pizza pizza;

    cout << "\nCodigo de pizza a eliminar: ";
    cin >> codigo;

    fstream archivo("PRODUCTO.BIN",
                   ios::in | ios::out | ios::binary);

    while (archivo.read((char*)&pizza, sizeof(Pizza))
           && encontrado == false)
    {
        if (pizza.codigo == codigo && pizza.eliminado == false)
        {
            encontrado = true;

            streampos posicion = archivo.tellg();

            pizza.eliminado = true;

            archivo.seekp(posicion - (streamoff)sizeof(Pizza));

            archivo.write((char*)&pizza, sizeof(Pizza));

            cout << "Pizza eliminada correctamente." << endl;
        }
    }

    if (encontrado == false)
    {
        cout << "La pizza no existe." << endl;
    }

    archivo.close();
}

void AdicionarVenta()
{
    int codigo, cantidad;
    char carnet[20];
    char tamano[20];
    Pizza pizza;

    cout << "\nCodigo de la pizza vendida: ";
    cin >> codigo;

    if (BuscarPizza(codigo, pizza))
    {
        cout << "Carnet del cliente: ";
        cin >> ws;
        cin.getline(carnet, 20);

        cout << "Tamano de la pizza: ";
        cin.getline(tamano, 20);

        cout << "Cantidad vendida: ";
        cin >> cantidad;

        if (cantidad > 0 && strcmp(tamano, pizza.tamano) == 0)
        {
            ofstream archivo("VENTAS.TXT", ios::app);

            if (archivo.good())
            {
                archivo << carnet << ";"
                        << codigo << ";"
                        << tamano << ";"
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
            cout << "Cantidad incorrecta o tamano distinto." << endl;
        }
    }
    else
    {
        cout << "La pizza no existe." << endl;
    }
}

void Menu()
{
    int opcion = 0;

    do
    {
        cout << "\n===== MENU PIZZERIA ELIS =====" << endl;
        cout << "1. Adicionar Pizza" << endl;
        cout << "2. Listado de Pizzas" << endl;
        cout << "3. Modificar precio por codigo" << endl;
        cout << "4. Eliminar una Pizza" << endl;
        cout << "5. Adicionar Venta de Pizzas" << endl;
        cout << "0. Salir" << endl;

        cout << "\nIngrese una opcion: ";
        cin >> opcion;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = -1;
        }

        switch (opcion)
        {
            case 1:
                AdicionarPizza();
                break;

            case 2:
                ListadoPizzas();
                break;

            case 3:
                ModificarPrecio();
                break;

            case 4:
                EliminarPizza();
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