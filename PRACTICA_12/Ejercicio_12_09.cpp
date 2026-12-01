// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 21/11/2026
// Numero de ejercicio: 9

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void CifrarMensaje(string NombreArchivo);

int main()
{
    string NombreArchivo = "mensaje.txt";

    CifrarMensaje(NombreArchivo);

    return 0;
}

void CifrarMensaje(string NombreArchivo)
{
    ifstream archivo;
    ofstream archivoSalida;

    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        archivoSalida.open("mensaje_cifrado.txt");

        if (archivoSalida.good())
        {
            char letra;

            while (archivo.get(letra))
            {
                if (letra >= 'A' && letra <= 'Z')
                {
                    letra = letra + 3;

                    if (letra > 'Z')
                    {
                        letra = letra - 26;
                    }
                }
                else if (letra >= 'a' && letra <= 'z')
                {
                    letra = letra + 3;

                    if (letra > 'z')
                    {
                        letra = letra - 26;
                    }
                }

                archivoSalida << letra;
            }

            archivoSalida.close();

            cout << "Mensaje cifrado correctamente." << endl;
            cout << "Archivo mensaje_cifrado.txt creado." << endl;
        }
        else
        {
            cout << "No se pudo crear el archivo de salida." << endl;
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir mensaje.txt." << endl;
    }
}