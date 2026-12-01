// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 20/11/2026
// Numero de ejercicio: 4

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void BuscarTexto(string NombreArchivo);

int main()
{
    string NombreArchivo = "datos.txt";

    BuscarTexto(NombreArchivo);

    return 0;
}

void BuscarTexto(string NombreArchivo)
{
    ifstream archivo;
    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        string linea;
        string busqueda;
        int contador = 0;

        cout << "Ingrese la palabra o frase a buscar: ";
        getline(cin, busqueda);

        if (busqueda != "")
        {
            while (getline(archivo, linea))
            {
                size_t posicion = linea.find(busqueda);

                while (posicion != string::npos)
                {
                    contador++;

                    posicion = linea.find(busqueda,
                                          posicion + busqueda.length());
                }
            }

            cout << "\nLa palabra o frase aparece "
                 << contador << " veces." << endl;
        }
        else
        {
            cout << "No ingreso ninguna palabra o frase." << endl;
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo." << endl;
    }
}