// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 1/12/2026
// Numero de ejercicio: 5

#include <iostream>
#include <vector>

using namespace std;

int SumarVector(vector<int> numeros, int n);

int main()
{
    vector<int> numeros;
    int cantidad, numero;

    cout << "Ingrese la cantidad de numeros: ";
    cin >> cantidad;

    if (cantidad > 0)
    {
        for (int i = 0; i < cantidad; i++)
        {
            cout << "Numero " << i + 1 << ": ";
            cin >> numero;

            numeros.push_back(numero);
        }

        cout << "La suma del vector es: "
             << SumarVector(numeros, cantidad) << endl;
    }
    else
    {
        cout << "Ingrese una cantidad mayor a cero." << endl;
    }

    return 0;
}

int SumarVector(vector<int> numeros, int n)
{
    if (n == 0)
    {
        return 0;
    }
    else
    {
        return numeros[n - 1] + SumarVector(numeros, n - 1);
    }
}