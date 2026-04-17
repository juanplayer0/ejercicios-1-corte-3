#include <iostream>
#include <map>
using namespace std;

class AuctionSystem {
private:
    // itemId -> {userId -> bidAmount}
    map<int, map<int, int>> subastas;

public:
    AuctionSystem() {}

    void addBid(int userId, int itemId, int bidAmount) {
        subastas[itemId][userId] = bidAmount;
        cout << "Oferta agregada!" << endl;
    }

    void updateBid(int userId, int itemId, int newAmount) {
        subastas[itemId][userId] = newAmount;
        cout << "Oferta actualizada!" << endl;
    }

    void removeBid(int userId, int itemId) {
        subastas[itemId].erase(userId);
        cout << "Oferta eliminada!" << endl;
    }

    int getHighestBidder(int itemId) {
        if (subastas.count(itemId) == 0 || subastas[itemId].empty())
            return -1;

        int mejorUsuario = -1;
        int mejorOferta = -1;

        for (auto& [userId, bidAmount] : subastas[itemId]) {
            if (bidAmount > mejorOferta || (bidAmount == mejorOferta && userId > mejorUsuario)) {
                mejorOferta = bidAmount;
                mejorUsuario = userId;
            }
        }
        return mejorUsuario;
    }
};

int main() {
    AuctionSystem* sistema = new AuctionSystem();
    int opcion;

    while (true) {
        cout << "\n1. Agregar oferta\n2. Actualizar oferta\n3. Eliminar oferta\n4. Ver mayor ofertante\n0. Salir\nOpcion: ";
        cin >> opcion;
        if (opcion == 0) break;

        if (opcion == 1) {
            int userId, itemId, bidAmount;
            cout << "ID usuario: "; cin >> userId;
            cout << "ID articulo: "; cin >> itemId;
            cout << "Monto oferta: "; cin >> bidAmount;
            sistema->addBid(userId, itemId, bidAmount);
        }

        if (opcion == 2) {
            int userId, itemId, newAmount;
            cout << "ID usuario: "; cin >> userId;
            cout << "ID articulo: "; cin >> itemId;
            cout << "Nuevo monto: "; cin >> newAmount;
            sistema->updateBid(userId, itemId, newAmount);
        }

        if (opcion == 3) {
            int userId, itemId;
            cout << "ID usuario: "; cin >> userId;
            cout << "ID articulo: "; cin >> itemId;
            sistema->removeBid(userId, itemId);
        }

        if (opcion == 4) {
            int itemId;
            cout << "ID articulo: "; cin >> itemId;
            int resultado = sistema->getHighestBidder(itemId);
            if (resultado == -1) cout << "No hay ofertas para este articulo" << endl;
            else cout << "Mayor ofertante: Usuario #" << resultado << endl;
        }
    }
    return 0;
}