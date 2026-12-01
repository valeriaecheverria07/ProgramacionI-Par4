// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 1/12/2026
// Numero de ejercicio: 7

#include <iostream>

using namespace std;

int SumaCuadrados(int n);

int main()
{
    int n;

    cout << "Ingrese un numero positivo: ";
    cin >> n;

    if (n > 0)
    {
        cout << "La suma de cuadrados es: "
             << SumaCuadrados(n) << endl;
    }
    else
    {
        cout << "Ingrese un numero mayor a cero." << endl;
    }

    return 0;
}

int SumaCuadrados(int n)
{
    if (n == 0)
    {
        return 0;
    }
    else
    {
        return n * n + SumaCuadrados(n - 1);
    }
}