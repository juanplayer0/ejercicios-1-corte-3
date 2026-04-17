#include <iostream>
#include <string>
using namespace std;

class Meetup {
private:
    int mes;
    int anio;

    int diasEnMes() {
        int dias[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        if (mes == 2 && (anio % 4 == 0 && (anio % 100 != 0 || anio % 400 == 0)))
            return 29;
        return dias[mes - 1];
    }

    // 0=Domingo, 1=Lunes, 2=Martes, 3=Miercoles, 4=Jueves, 5=Viernes, 6=Sabado
    int diaDeSemana(int dia) {
        // algoritmo de Zeller simplificado
        int m = mes, y = anio;
        if (m < 3) { m += 12; y--; }
        int k = y % 100, j = y / 100;
        int h = (dia + (13*(m+1))/5 + k + k/4 + j/4 - 2*j) % 7;
        return (h + 6) % 7; // convertir a 0=Domingo
    }

    int numeroDia(string weekday) {
        if (weekday == "Sunday")    return 0;
        if (weekday == "Monday")    return 1;
        if (weekday == "Tuesday")   return 2;
        if (weekday == "Wednesday") return 3;
        if (weekday == "Thursday")  return 4;
        if (weekday == "Friday")    return 5;
        return 6; // Saturday
    }

public:
    Meetup(int mes, int anio) : mes(mes), anio(anio) {}

    int date(string weekday, string week) {
        int diaObjetivo = numeroDia(weekday);

        if (week == "teenth") {
            for (int dia = 13; dia <= 19; dia++)
                if (diaDeSemana(dia) == diaObjetivo) return dia;
        }

        if (week == "last") {
            for (int dia = diasEnMes(); dia >= diasEnMes() - 6; dia--)
                if (diaDeSemana(dia) == diaObjetivo) return dia;
        }

        int semana = 0;
        if (week == "first")  semana = 1;
        if (week == "second") semana = 2;
        if (week == "third")  semana = 3;
        if (week == "fourth") semana = 4;

        int contador = 0;
        for (int dia = 1; dia <= diasEnMes(); dia++) {
            if (diaDeSemana(dia) == diaObjetivo) {
                contador++;
                if (contador == semana) return dia;
            }
        }
        return -1;
    }
};

int main() {
    int mes, anio;
    string weekday, week;

    cout << "Ingrese el año: "; cin >> anio;
    cout << "Ingrese el mes (1-12): "; cin >> mes;
    cout << "Ingrese el dia de la semana (Sunday/Monday/Tuesday/Wednesday/Thursday/Friday/Saturday): ";
    cin >> weekday;
    cout << "Ingrese la semana (first/second/third/fourth/last/teenth): ";
    cin >> week;

    Meetup* meetup = new Meetup(mes, anio);
    int resultado = meetup->date(weekday, week);

    if (resultado == -1)
        cout << "No se encontro la fecha" << endl;
    else
        cout << "La fecha es: " << anio << "-" << mes << "-" << resultado << endl;

    return 0;
}