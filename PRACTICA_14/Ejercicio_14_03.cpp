// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 1/12/2026
// Numero de ejercicio: 3

#include <iostream>

using namespace std;

int Fibonacci(int n);

int main()
{
    int n;

    cout << "Ingrese la posicion de Fibonacci: ";
    cin >> n;

    if (n >= 0)
    {
        cout << "Resultado: " << Fibonacci(n) << endl;
    }
    else
    {
        cout << "Ingrese un numero mayor o igual a cero." << endl;
    }

    return 0;
}

int Fibonacci(int n)
{
    if (n == 0)
    {
        return 0;
    }
    else if (n == 1)
    {
        return 1;
    }
    else
    {
        return Fibonacci(n - 1) + Fibonacci(n - 2);
    }
}