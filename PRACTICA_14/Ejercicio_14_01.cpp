// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 1/12/2026
// Numero de ejercicio: 1

#include <iostream>

using namespace std;

int SumarDigitos(int numero);

int main()
{
    int numero;

    cout << "Ingrese un numero entero positivo: ";
    cin >> numero;

    if (numero > 0)
    {
        cout << "La suma de sus digitos es: "
             << SumarDigitos(numero) << endl;
    }
    else
    {
        cout << "Debe ingresar un numero positivo." << endl;
    }

    return 0;
}

int SumarDigitos(int numero)
{
    if (numero < 10)
    {
        return numero;
    }
    else
    {
        return numero % 10 + SumarDigitos(numero / 10);
    }
}