// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 20/11/2026
// Numero de ejercicio: 4

#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>

using namespace std;

struct Estudiante
{
    char carnet[15];
    char nombres[30];
    char apellidos[30];
    char materia[40];
    int paralelo;
    float nota1;
    float nota2;
    float nota3;
    bool tieneNotas;
    bool eliminado;
};

void Menu();
void AdicionarEstudiante();
void ListadoEstudiantes();
void EliminarEstudiante();
void AdicionarNotas();
bool ExisteEstudiante(char carnet[], char materia[], int paralelo);

int main()
{
    Menu();
    return 0;
}

bool ExisteEstudiante(char carnet[], char materia[], int paralelo)
{
    ifstream archivo("ESTUDIANTES.BIN", ios::binary);
    Estudiante estudiante;
    bool existe = false;

    while (archivo.read((char*)&estudiante, sizeof(Estudiante)))
    {
        if (strcmp(estudiante.carnet, carnet) == 0 &&
            strcmp(estudiante.materia, materia) == 0 &&
            estudiante.paralelo == paralelo &&
            estudiante.eliminado == false)
        {
            existe = true;
        }
    }

    archivo.close();
    return existe;
}

void AdicionarEstudiante()
{
    Estudiante estudiante = {};

    cout << "\nCarnet de identidad: ";
    cin >> ws;
    cin.getline(estudiante.carnet, 15);

    cout << "Nombres: ";
    cin.getline(estudiante.nombres, 30);

    cout << "Apellidos: ";
    cin.getline(estudiante.apellidos, 30);

    cout << "Materia: ";
    cin.getline(estudiante.materia, 40);

    cout << "Paralelo: ";
    cin >> estudiante.paralelo;

    if (ExisteEstudiante(estudiante.carnet, estudiante.materia,
                         estudiante.paralelo))
    {
        cout << "El estudiante ya esta registrado en esa materia." << endl;
    }
    else
    {
        estudiante.tieneNotas = false;
        estudiante.eliminado = false;

        ofstream archivo("ESTUDIANTES.BIN", ios::binary | ios::app);

        if (archivo.good())
        {
            archivo.write((char*)&estudiante, sizeof(Estudiante));
            cout << "Estudiante registrado correctamente." << endl;
        }
        else
        {
            cout << "No se pudo guardar el estudiante." << endl;
        }

        archivo.close();
    }
}

void ListadoEstudiantes()
{
    ifstream archivo("ESTUDIANTES.BIN", ios::binary);
    Estudiante estudiante;
    int cantidad = 0;
    float suma = 0;
    float notaFinal;

    cout << "\n===== LISTADO DE ESTUDIANTES =====" << endl;

    if (archivo.good())
    {
        while (archivo.read((char*)&estudiante, sizeof(Estudiante)))
        {
            if (estudiante.eliminado == false)
            {
                cantidad++;
                notaFinal = 0;

                cout << "\nCarnet: " << estudiante.carnet << endl;
                cout << "Nombres: " << estudiante.nombres << endl;
                cout << "Apellidos: " << estudiante.apellidos << endl;
                cout << "Materia: " << estudiante.materia << endl;
                cout << "Paralelo: " << estudiante.paralelo << endl;

                if (estudiante.tieneNotas == true)
                {
                    notaFinal = estudiante.nota1 * 0.3333f +
                                estudiante.nota2 * 0.3333f +
                                estudiante.nota3 * 0.3334f;

                    cout << fixed << setprecision(1);
                    cout << "Nota habilitacion: " << notaFinal << endl;

                    if (estudiante.nota1 >= 60 &&
                        estudiante.nota2 >= 60 &&
                        estudiante.nota3 >= 60)
                    {
                        cout << "Estado: HABILITADO" << endl;
                    }
                    else
                    {
                        cout << "Estado: NO HABILITADO" << endl;
                        cout << "Tiene alguna nota menor a 60." << endl;
                    }
                }
                else
                {
                    cout << "Nota habilitacion: 0.0" << endl;
                    cout << "Estado: SIN NOTAS" << endl;
                }

                suma = suma + notaFinal;
            }
        }

        if (cantidad > 0)
        {
            cout << fixed << setprecision(1);
            cout << "\nPromedio general: " << suma / cantidad << endl;
        }
        else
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

void EliminarEstudiante()
{
    char carnet[15];
    char materia[40];
    int paralelo;
    bool encontrado = false;
    Estudiante estudiante;

    cout << "\nCarnet del estudiante: ";
    cin >> ws;
    cin.getline(carnet, 15);

    cout << "Materia: ";
    cin.getline(materia, 40);

    cout << "Paralelo: ";
    cin >> paralelo;

    fstream archivo("ESTUDIANTES.BIN",
                   ios::in | ios::out | ios::binary);

    while (archivo.read((char*)&estudiante, sizeof(Estudiante)) &&
           encontrado == false)
    {
        if (strcmp(estudiante.carnet, carnet) == 0 &&
            strcmp(estudiante.materia, materia) == 0 &&
            estudiante.paralelo == paralelo &&
            estudiante.eliminado == false)
        {
            encontrado = true;

            streampos posicion = archivo.tellg();

            estudiante.eliminado = true;

            archivo.seekp(posicion - (streamoff)sizeof(Estudiante));
            archivo.write((char*)&estudiante, sizeof(Estudiante));

            cout << "Estudiante eliminado correctamente." << endl;
        }
    }

    if (encontrado == false)
    {
        cout << "No se encontro al estudiante." << endl;
    }

    archivo.close();
}

void AdicionarNotas()
{
    char carnet[15];
    char materia[40];
    int paralelo;
    bool encontrado = false;
    Estudiante estudiante;

    cout << "\nCarnet del estudiante: ";
    cin >> ws;
    cin.getline(carnet, 15);

    cout << "Materia: ";
    cin.getline(materia, 40);

    cout << "Paralelo: ";
    cin >> paralelo;

    fstream archivo("ESTUDIANTES.BIN",
                   ios::in | ios::out | ios::binary);

    while (archivo.read((char*)&estudiante, sizeof(Estudiante)) &&
           encontrado == false)
    {
        if (strcmp(estudiante.carnet, carnet) == 0 &&
            strcmp(estudiante.materia, materia) == 0 &&
            estudiante.paralelo == paralelo &&
            estudiante.eliminado == false)
        {
            encontrado = true;

            streampos posicion = archivo.tellg();

            if (estudiante.tieneNotas == true)
            {
                cout << "Este estudiante ya tiene notas registradas." << endl;
            }
            else
            {
                cout << "Nota 1 (33.33%): ";
                cin >> estudiante.nota1;

                cout << "Nota 2 (33.33%): ";
                cin >> estudiante.nota2;

                cout << "Nota 3 (33.34%): ";
                cin >> estudiante.nota3;

                if (estudiante.nota1 >= 0 && estudiante.nota1 <= 100 &&
                    estudiante.nota2 >= 0 && estudiante.nota2 <= 100 &&
                    estudiante.nota3 >= 0 && estudiante.nota3 <= 100)
                {
                    estudiante.tieneNotas = true;

                    archivo.seekp(posicion - (streamoff)sizeof(Estudiante));
                    archivo.write((char*)&estudiante, sizeof(Estudiante));

                    cout << "Notas guardadas correctamente." << endl;
                }
                else
                {
                    cout << "Las notas deben estar entre 0 y 100." << endl;
                }
            }
        }
    }

    if (encontrado == false)
    {
        cout << "No se encontro al estudiante." << endl;
    }

    archivo.close();
}

void Menu()
{
    int opcion = 0;

    do
    {
        cout << "\n===== MENU NOTAS UCB =====" << endl;
        cout << "1. Adicionar Estudiante" << endl;
        cout << "2. Listado de Estudiantes Habilitados" << endl;
        cout << "3. Eliminar un Estudiante" << endl;
        cout << "4. Adicionar notas habilitacion" << endl;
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
                AdicionarEstudiante();
                break;

            case 2:
                ListadoEstudiantes();
                break;

            case 3:
                EliminarEstudiante();
                break;

            case 4:
                AdicionarNotas();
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