// PRACTICA 12  ARCHIVOS DE TEXTO
// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 20/11/2026
// Numero de ejercicio: 1

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void EscribirNombres(string NombreArchivo);
void LeerNombres(string NombreArchivo);

int main()
{
    string NombreArchivo = "nombres.txt";

    EscribirNombres(NombreArchivo);
    LeerNombres(NombreArchivo);

    return 0;
}

void EscribirNombres(string NombreArchivo)
{
    ofstream archivo;
    archivo.open(NombreArchivo, ios::app);

    if (archivo.good())
    {
        int cantidad;
        string nombre;

        cout << "Ingrese la cantidad de nombres: ";
        cin >> cantidad;

        while (cantidad <= 0)
        {
            cout << "Ingrese una cantidad mayor a cero: ";
            cin >> cantidad;
        }

        for (int i = 0; i < cantidad; i++)
        {
            cout << "Nombre " << i + 1 << ": ";
            cin >> ws;
            getline(cin, nombre);

            archivo << nombre << endl;
        }

        archivo.close();
        cout << "\nNombres guardados correctamente." << endl;
    }
    else
    {
        cout << "No se pudo abrir el archivo." << endl;
    }
}

void LeerNombres(string NombreArchivo)
{
    ifstream archivo;
    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        string nombre;

        cout << "\nNOMBRES GUARDADOS:" << endl;

        while (getline(archivo, nombre))
        {
            cout << nombre << endl;
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo leer el archivo." << endl;
    }
}