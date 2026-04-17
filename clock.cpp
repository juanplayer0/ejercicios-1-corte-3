#include <iostream>
using namespace std;

class Clock {
private:
    int minutosTotales;

public:
    Clock(int horas, int minutos) {
        minutosTotales = (horas * 60 + minutos) % 1440;
        if (minutosTotales < 0) minutosTotales += 1440;
    }

    Clock& add(int minutos) {
        minutosTotales = (minutosTotales + minutos) % 1440;
        if (minutosTotales < 0) minutosTotales += 1440;
        return *this;
    }

    Clock& subtract(int minutos) {
        return add(-minutos);
    }

    bool operator==(const Clock& otro) const {
        return minutosTotales == otro.minutosTotales;
    }

    void print() {
        cout << minutosTotales / 60 << ":" ;
        if (minutosTotales % 60 < 10) cout << "0";
        cout << minutosTotales % 60 << endl;
    }
};

int main() {
    int opcion;
    int horas, minutos;

    cout << "Ingrese la hora inicial" << endl;
    cout << "Horas: "; cin >> horas;
    cout << "Minutos: "; cin >> minutos;

    Clock* reloj = new Clock(horas, minutos);

    while (true) {
        cout << "\nHora actual: "; reloj->print();
        cout << "1. Agregar minutos\n2. Restar minutos\n3. Comparar con otro reloj\n0. Salir\nOpcion: ";
        cin >> opcion;
        if (opcion == 0) break;

        if (opcion == 1) {
            int mins;
            cout << "Minutos a agregar: "; cin >> mins;
            reloj->add(mins);
        }

        if (opcion == 2) {
            int mins;
            cout << "Minutos a restar: "; cin >> mins;
            reloj->subtract(mins);
        }

        if (opcion == 3) {
            cout << "Ingrese otro reloj para comparar" << endl;
            cout << "Horas: "; cin >> horas;
            cout << "Minutos: "; cin >> minutos;
            Clock otro(horas, minutos);
            cout << ((*reloj == otro) ? "Los relojes son iguales!" : "Los relojes son diferentes!") << endl;
        }
    }
    return 0;
}