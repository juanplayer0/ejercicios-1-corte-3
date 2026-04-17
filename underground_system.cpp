#include <iostream>
#include <map>
#include <string>
using namespace std;

class UndergroundSystem {
private:
    map<int, pair<string, int>> clientesEnViaje;
    map<string, pair<double, int>> tiemposRutas;

public:
    UndergroundSystem() {}

    void checkIn(int id, string stationName, int t) {
        clientesEnViaje[id] = {stationName, t};
    }

    void checkOut(int id, string stationName, int t) {
        auto [estacion, tiempoInicio] = clientesEnViaje[id];
        string ruta = estacion + "-" + stationName;
        tiemposRutas[ruta].first += t - tiempoInicio;
        tiemposRutas[ruta].second++;
        clientesEnViaje.erase(id);
    }

    double getAverageTime(string startStation, string endStation) {
        auto& ruta = tiemposRutas[startStation + "-" + endStation];
        return ruta.first / ruta.second;
    }
};

int main() {
    UndergroundSystem* metro = new UndergroundSystem();
    int opcion;

    while (true) {
        cout << "\n1. Check in\n2. Check out\n3. Tiempo promedio\n0. Salir\nOpcion: ";
        cin >> opcion;
        if (opcion == 0) break;

        if (opcion == 1 || opcion == 2) {
            int id, tiempo;
            string estacion;
            cout << "ID cliente: "; cin >> id;
            cout << "Estacion: "; cin >> estacion;
            cout << "Tiempo: "; cin >> tiempo;
            if (opcion == 1) metro->checkIn(id, estacion, tiempo);
            else metro->checkOut(id, estacion, tiempo);
            cout << (opcion == 1 ? "Check in" : "Check out") << " exitoso!" << endl;
        }

        if (opcion == 3) {
            string inicio, fin;
            cout << "Estacion inicio: "; cin >> inicio;
            cout << "Estacion fin: "; cin >> fin;
            cout << "Tiempo promedio: " << metro->getAverageTime(inicio, fin) << endl;
        }
    }
    return 0;
}