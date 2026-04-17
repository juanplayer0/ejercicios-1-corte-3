#include <iostream>
#include <vector>
using namespace std;

class ATM {
private:
    vector<long long> billetes;
    vector<int> valores = {20, 50, 100, 200, 500};

public:
    ATM() : billetes(5, 0) {}

    void deposit(vector<int> banknotesCount) {
        for (int i = 0; i < 5; i++)
            billetes[i] += banknotesCount[i];
        cout << "Deposito exitoso!" << endl;
    }

    vector<int> withdraw(int amount) {
        vector<int> resultado(5, 0);

        for (int i = 4; i >= 0; i--) {
            resultado[i] = min((long long)amount / valores[i], billetes[i]);
            amount -= resultado[i] * valores[i];
        }

        if (amount != 0) {
            cout << "No es posible retirar esa cantidad" << endl;
            return {-1};
        }

        for (int i = 0; i < 5; i++)
            billetes[i] -= resultado[i];

        return resultado;
    }
};

int main() {
    ATM* atm = new ATM();
    int opcion;

    while (true) {
        cout << "\n1. Depositar\n2. Retirar\n0. Salir\nOpcion: ";
        cin >> opcion;
        if (opcion == 0) break;

        if (opcion == 1) {
            vector<int> deposito(5);
            cout << "Ingrese cantidad de billetes ($20 $50 $100 $200 $500): ";
            for (int i = 0; i < 5; i++) cin >> deposito[i];
            atm->deposit(deposito);
        }

        if (opcion == 2) {
            int amount;
            cout << "Ingrese monto a retirar: ";
            cin >> amount;
            vector<int> resultado = atm->withdraw(amount);
            if (resultado[0] == -1) return 0;
            cout << "Billetes entregados:" << endl;
            vector<int> valores = {20, 50, 100, 200, 500};
            for (int i = 0; i < 5; i++)
                if (resultado[i] > 0)
                    cout << "$" << valores[i] << ": " << resultado[i] << endl;
        }
    }
    return 0;
}