// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 26-11-2026
// Numero de ejercicio: 8

#include <iostream>

using namespace std;

void Ullman(int n);

int main()
{
    int n;

    cout << "Ingrese un numero mayor a 1: ";
    cin >> n;

    if (n > 1)
    {
        cout << "Secuencia de Ullman: " << endl;
        Ullman(n);
    }
    else
    {
        cout << "Debe ingresar un numero mayor a 1." << endl;
    }

    return 0;
}

void Ullman(int n)
{
    cout << n << " ";

    if (n == 1)
    {
        cout << endl;
    }
    else
    {
        if (n % 2 == 0)
        {
            Ullman(n / 2);
        }
        else
        {
            Ullman(n * 3 + 1);
        }
    }
}