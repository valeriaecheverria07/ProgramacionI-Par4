// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 21/11/2026
// Numero de ejercicio: 8

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

void ContarDatos(string NombreArchivo);

int main()
{
    string NombreArchivo = "documento.txt";

    ContarDatos(NombreArchivo);

    return 0;
}

void ContarDatos(string NombreArchivo)
{
    ifstream archivo;
    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        string linea;
        string palabra;

        int lineas = 0;
        int palabras = 0;
        int caracteres = 0;

        while (getline(archivo, linea))
        {
            lineas++;

            caracteres = caracteres + linea.length();

            istringstream datos(linea);

            while (datos >> palabra)
            {
                palabras++;
            }
        }

        cout << "\n===== RESULTADOS =====" << endl;
        cout << "Total de lineas: " << lineas << endl;
        cout << "Total de palabras: " << palabras << endl;
        cout << "Total de caracteres: " << caracteres << endl;

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir documento.txt." << endl;
    }
}