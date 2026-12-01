// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 1/12/2026
// Numero de ejercicio: 4

#include <iostream>

using namespace std;

int MCD(int a, int b);

int main()
{
    int a, b;

    cout << "Ingrese el primer numero: ";
    cin >> a;

    cout << "Ingrese el segundo numero: ";
    cin >> b;

    if (a < 0)
    {
        a = -a;
    }

    if (b < 0)
    {
        b = -b;
    }

    if (a == 0 && b == 0)
    {
        cout << "El MCD de ambos ceros no esta definido." << endl;
    }
    else
    {
        cout << "El MCD es: " << MCD(a, b) << endl;
    }

    return 0;
}

int MCD(int a, int b)
{
    if (b == 0)
    {
        return a;
    }
    else
    {
        return MCD(b, a % b);
    }
}