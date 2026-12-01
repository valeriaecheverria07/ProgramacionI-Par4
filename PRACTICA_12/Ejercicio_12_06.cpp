// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 21/11/2026
// Numero de ejercicio: 6

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void FiltrarTemperaturas(string NombreArchivo);

int main()
{
    string NombreArchivo = "temperaturas.txt";

    FiltrarTemperaturas(NombreArchivo);

    return 0;
}

void FiltrarTemperaturas(string NombreArchivo)
{
    ifstream archivo;
    ofstream archivoSalida;

    archivo.open(NombreArchivo);

    if (archivo.good())
    {
        archivoSalida.open("altas_temperaturas.txt");

        if (archivoSalida.good())
        {
            string ciudad;
            float temperatura;
            float N;
            int contador = 0;

            cout << "Ingrese la temperatura limite: ";
            cin >> N;

            while (archivo >> ciudad >> temperatura)
            {
                if (temperatura > N)
                {
                    archivoSalida << ciudad << " "
                                  << temperatura << endl;

                    contador++;
                }
            }

            cout << "\nCiudades con temperatura superior a "
                 << N << " grados: " << contador << endl;

            cout << "Archivo altas_temperaturas.txt creado."
                 << endl;

            archivoSalida.close();
        }
        else
        {
            cout << "No se pudo crear el archivo de salida."
                 << endl;
        }

        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir temperaturas.txt." << endl;
    }
}