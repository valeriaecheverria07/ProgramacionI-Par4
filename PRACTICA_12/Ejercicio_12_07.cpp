// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 21/11/2026
// Numero de ejercicio: 7

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

void CalcularPromedios(string NombreArchivo);

int main()
{
    string NombreArchivo = "calificaciones.txt";

    CalcularPromedios(NombreArchivo);

    return 0;
}

void CalcularPromedios(string NombreArchivo)
{
    ifstream archivo;
    ofstream archivoSalida;

    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        archivoSalida.open("promedios.txt");

        if (archivoSalida.good())
        {
            string linea;
            string nombre;
            float nota;
            float suma;
            float promedio;
            int cantidad;

            while (getline(archivo, linea))
            {
                istringstream datos(linea);

                datos >> nombre;

                suma = 0;
                cantidad = 0;

                while (datos >> nota)
                {
                    suma = suma + nota;
                    cantidad++;
                }

                if (cantidad > 0)
                {
                    promedio = suma / cantidad;

                    archivoSalida << nombre << " "
                                  << promedio << endl;

                    cout << nombre << " - Promedio: "
                         << promedio << endl;
                }
            }

            archivoSalida.close();

            cout << "\nArchivo promedios.txt creado." << endl;
        }
        else
        {
            cout << "No se pudo crear promedios.txt." << endl;
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir calificaciones.txt." << endl;
    }
}