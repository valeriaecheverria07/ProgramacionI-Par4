// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 21/11/2026
// Numero de ejercicio: 5

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

struct Producto
{
    string nombre;
    float precio;
};

void ActualizarPrecio(string NombreArchivo);
void MostrarProductos(string NombreArchivo);

int main()
{
    string NombreArchivo = "productos.txt";

    ActualizarPrecio(NombreArchivo);
    MostrarProductos(NombreArchivo);

    return 0;
}

void ActualizarPrecio(string NombreArchivo)
{
    ifstream archivo;
    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        vector<Producto> productos;
        Producto producto;

        while (archivo >> producto.nombre >> producto.precio)
        {
            productos.push_back(producto);
        }

        archivo.close();

        string nombreBuscado;
        float nuevoPrecio;
        bool encontrado = false;

        cout << "Ingrese el nombre del producto: ";
        cin >> nombreBuscado;

        for (int i = 0; i < productos.size(); i++)
        {
            if (productos[i].nombre == nombreBuscado && encontrado == false)
            {
                cout << "Precio actual: " << productos[i].precio << endl;

                cout << "Ingrese el nuevo precio: ";
                cin >> nuevoPrecio;

                if (nuevoPrecio >= 0)
                {
                    productos[i].precio = nuevoPrecio;
                    encontrado = true;
                }
                else
                {
                    cout << "El precio no puede ser negativo." << endl;
                }
            }
        }

        if (encontrado == true)
        {
            ofstream archivo;
            archivo.open(NombreArchivo);

            if (archivo.good())
            {
                for (int i = 0; i < productos.size(); i++)
                {
                    archivo << productos[i].nombre << " "
                            << fixed << setprecision(2)
                            << productos[i].precio << endl;
                }

                archivo.close();

                cout << "\nPrecio actualizado correctamente." << endl;
            }
            else
            {
                cout << "No se pudo guardar el archivo." << endl;
            }
        }
        else
        {
            cout << "No se actualizo ningun producto." << endl;
        }
    }
    else
    {
        cout << "No se pudo abrir el archivo productos.txt." << endl;
    }
}

void MostrarProductos(string NombreArchivo)
{
    ifstream archivo;
    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        Producto producto;

        cout << "\n===== LISTA DE PRODUCTOS =====" << endl;

        while (archivo >> producto.nombre >> producto.precio)
        {
            cout << producto.nombre << " - Bs "
                 << fixed << setprecision(2)
                 << producto.precio << endl;
        }

        archivo.close();
    }
}