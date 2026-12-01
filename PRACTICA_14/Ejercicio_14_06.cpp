// Materia: Programacion I, Paralelo 4
// Autor: Valeria Fernanda Echeverria Urena
// Fecha creacion: 1/12/2026
// Numero de ejercicio: 6

#include <iostream>
#include <vector>

using namespace std;

bool CompararVectores(vector<int> &a, vector<int> &b, int posicion);

int main()
{
    vector<int> vector1, vector2;
    int cantidad1, cantidad2, numero;

    cout << "Cantidad de elementos del primer vector: ";
    cin >> cantidad1;

    cout << "Cantidad de elementos del segundo vector: ";
    cin >> cantidad2;

    if (cantidad1 >= 0 && cantidad2 >= 0)
    {
        cout << "\nPRIMER VECTOR" << endl;

        for (int i = 0; i < cantidad1; i++)
        {
            cout << "Numero " << i + 1 << ": ";
            cin >> numero;
            vector1.push_back(numero);
        }

        cout << "\nSEGUNDO VECTOR" << endl;

        for (int i = 0; i < cantidad2; i++)
        {
            cout << "Numero " << i + 1 << ": ";
            cin >> numero;
            vector2.push_back(numero);
        }

        if (CompararVectores(vector1, vector2, 0))
        {
            cout << "\nLos vectores son iguales." << endl;
        }
        else
        {
            cout << "\nLos vectores son diferentes." << endl;
        }
    }
    else
    {
        cout << "La cantidad no puede ser negativa." << endl;
    }

    return 0;
}

bool CompararVectores(vector<int> &a, vector<int> &b, int posicion)
{
    if (a.size() != b.size())
    {
        return false;
    }
    else if (posicion == a.size())
    {
        return true;
    }
    else if (a[posicion] != b[posicion])
    {
        return false;
    }
    else
    {
        return CompararVectores(a, b, posicion + 1);
    }
}