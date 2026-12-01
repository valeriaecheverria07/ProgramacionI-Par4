// Materia: Programación I, Paralelo 4
// Autor: Valeria Fernanda Echeverría Ureña
// Fecha creación: 20/11/2026
// Número de ejercicio: 2

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void ContarPalabras(string NombreArchivo);

int main()
{
    string NombreArchivo = "texto.txt";

    ContarPalabras(NombreArchivo);

    return 0;
}

void ContarPalabras(string NombreArchivo)
{
    ifstream archivo;
    archivo.open(NombreArchivo);

    string palabra;
    int contador = 0;

    if (archivo.good())
    {
        while (archivo >> palabra)
        {
            contador++;
        }

        cout << "Cantidad de palabras: " << contador << endl;

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo." << endl;
    }
}