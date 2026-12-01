// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 1/12/2026
// Numero de ejercicio: 2

#include <iostream>

using namespace std;

int Potencia(int base, int exponente);

int main()
{
    int base, exponente;

    cout << "Ingrese la base: ";
    cin >> base;

    cout << "Ingrese el exponente: ";
    cin >> exponente;

    if (exponente >= 0)
    {
        cout << "Resultado: "
             << Potencia(base, exponente) << endl;
    }
    else
    {
        cout << "Ingrese un exponente mayor o igual a cero." << endl;
    }

    return 0;
}

int Potencia(int base, int exponente)
{
    if (exponente == 0)
    {
        return 1;
    }
    else
    {
        return base * Potencia(base, exponente - 1);
    }
}