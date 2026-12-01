// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 23/11/2026
// Numero de ejercicio: 1

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

struct structEstudiante
{
    char ci[10];
    char nombres[30];
    char apellidos[30];
};

struct structNotas
{
    char ci[10];
    char materia[30];
    int nota;
};

bool ExisteEstudiante(char ci[]);
bool ExisteNota(char ci[], char materia[]);
void IngresarEstudiante();
void IngresarNota();
void ReporteEstudiantes();
void Menu();

int main()
{
    Menu();
    return 0;
}

bool ExisteEstudiante(char ci[])
{
    ifstream archivo("Estudiantes.bin", ios::binary);
    structEstudiante estudiante;
    bool existe = false;

    while (archivo.read((char*)&estudiante, sizeof(structEstudiante)))
    {
        if (strcmp(estudiante.ci, ci) == 0)
        {
            existe = true;
        }
    }

    archivo.close();
    return existe;
}

bool ExisteNota(char ci[], char materia[])
{
    ifstream archivo("Notas.bin", ios::binary);
    structNotas datos;
    bool existe = false;

    while (archivo.read((char*)&datos, sizeof(structNotas)))
    {
        if (strcmp(datos.ci, ci) == 0 &&
            strcmp(datos.materia, materia) == 0)
        {
            existe = true;
        }
    }

    archivo.close();
    return existe;
}

void IngresarEstudiante()
{
    structEstudiante estudiante = {};

    cout << "\nCarnet de identidad: ";
    cin >> ws;
    cin.getline(estudiante.ci, 10);

    if (ExisteEstudiante(estudiante.ci))
    {
        cout << "El estudiante ya esta registrado." << endl;
    }
    else
    {
        cout << "Nombres: ";
        cin.getline(estudiante.nombres, 30);

        cout << "Apellidos: ";
        cin.getline(estudiante.apellidos, 30);

        ofstream archivo("Estudiantes.bin", ios::binary | ios::app);

        if (archivo.good())
        {
            archivo.write((char*)&estudiante, sizeof(structEstudiante));

            cout << "Estudiante registrado correctamente." << endl;
        }
        else
        {
            cout << "No se pudo abrir el archivo." << endl;
        }

        archivo.close();
    }
}

void IngresarNota()
{
    structNotas datos = {};

    cout << "\nCarnet del estudiante: ";
    cin >> ws;
    cin.getline(datos.ci, 10);

    if (ExisteEstudiante(datos.ci) == false)
    {
        cout << "El estudiante no existe." << endl;
    }
    else
    {
        cout << "Materia: ";
        cin.getline(datos.materia, 30);

        if (ExisteNota(datos.ci, datos.materia))
        {
            cout << "Ya tiene nota en esa materia." << endl;
        }
        else
        {
            cout << "Nota (0 a 100): ";
            cin >> datos.nota;

            if (datos.nota >= 0 && datos.nota <= 100)
            {
                ofstream archivo("Notas.bin", ios::binary | ios::app);

                if (archivo.good())
                {
                    archivo.write((char*)&datos, sizeof(structNotas));

                    cout << "Nota guardada correctamente." << endl;
                }
                else
                {
                    cout << "No se pudo abrir el archivo." << endl;
                }

                archivo.close();
            }
            else
            {
                cout << "La nota debe estar entre 0 y 100." << endl;
            }
        }
    }
}

void ReporteEstudiantes()
{
    ifstream archivo("Estudiantes.bin", ios::binary);

    structEstudiante estudiante;
    structNotas datos;
    bool hayEstudiantes = false;

    if (archivo.good())
    {
        cout << "\n===== REPORTE DE ESTUDIANTES =====" << endl;

        while (archivo.read((char*)&estudiante, sizeof(structEstudiante)))
        {
            hayEstudiantes = true;

            cout << "\nCI: " << estudiante.ci << endl;
            cout << "Nombres: " << estudiante.nombres << endl;
            cout << "Apellidos: " << estudiante.apellidos << endl;
            cout << "Materias y notas:" << endl;

            ifstream notas("Notas.bin", ios::binary);
            bool tieneNotas = false;

            while (notas.read((char*)&datos, sizeof(structNotas)))
            {
                if (strcmp(datos.ci, estudiante.ci) == 0)
                {
                    cout << datos.materia << ": " << datos.nota << endl;
                    tieneNotas = true;
                }
            }

            notas.close();

            if (tieneNotas == false)
            {
                cout << "Sin notas registradas." << endl;
            }
        }

        if (hayEstudiantes == false)
        {
            cout << "No hay estudiantes registrados." << endl;
        }
    }
    else
    {
        cout << "No hay estudiantes registrados." << endl;
    }

    archivo.close();
}

void Menu()
{
    int opcion;

    do
    {
        cout << "\n===== MENU ESTUDIANTES =====" << endl;
        cout << "1. Ingreso de datos estudiantes" << endl;
        cout << "2. Ingreso de materias y notas" << endl;
        cout << "3. Reporte de estudiantes y notas" << endl;
        cout << "0. Salir" << endl;

        cout << "\nElija una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
            case 1:
                IngresarEstudiante();
                break;

            case 2:
                IngresarNota();
                break;

            case 3:
                ReporteEstudiantes();
                break;

            case 0:
                cout << "Saliendo del programa." << endl;
                break;

            default:
                cout << "Opcion incorrecta." << endl;
                break;
        }

    } while (opcion != 0);
}