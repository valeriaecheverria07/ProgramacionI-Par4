// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 20/11/2026
// Numero de ejercicio: 3

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Estudiante
{
    string nombre;
    int edad;
    float promedio;
};

void RegistrarEstudiantes(string NombreArchivo);
void MostrarEstudiantes(string NombreArchivo);

int main()
{
    string NombreArchivo = "estudiantes.txt";

    RegistrarEstudiantes(NombreArchivo);
    MostrarEstudiantes(NombreArchivo);

    return 0;
}

void RegistrarEstudiantes(string NombreArchivo)
{
    ofstream archivo;
    archivo.open(NombreArchivo, ios::app);

    if (archivo.good())
    {
        int cantidad;
        Estudiante estudiante;

        cout << "Cuantos estudiantes desea registrar: ";
        cin >> cantidad;

        for (int i = 0; i < cantidad; i++)
        {
            cout << "\nESTUDIANTE " << i + 1 << endl;

            cout << "Nombre: ";
            cin >> ws;
            getline(cin, estudiante.nombre);

            cout << "Edad: ";
            cin >> estudiante.edad;

            cout << "Promedio: ";
            cin >> estudiante.promedio;

            archivo << "Nombre: " << estudiante.nombre << endl;
            archivo << "Edad: " << estudiante.edad << endl;
            archivo << "Promedio: " << estudiante.promedio << endl;
            archivo << endl;
        }

        archivo.close();

        cout << "\nEstudiantes guardados correctamente." << endl;
    }
    else
    {
        cout << "No se pudo abrir el archivo." << endl;
    }
}

void MostrarEstudiantes(string NombreArchivo)
{
    ifstream archivo;
    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        string linea;

        cout << "\n===== ESTUDIANTES REGISTRADOS =====" << endl;

        while (getline(archivo, linea))
        {
            cout << linea << endl;
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo leer el archivo." << endl;
    }
}