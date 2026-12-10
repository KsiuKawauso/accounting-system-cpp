#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <windows.h>

using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

vector<menuItemType> menuList;

void getData() {
    ifstream meniuFailas("menu.txt");

    if (!meniuFailas) {
        cout << "Nepavyko atidaryti meniu failo!" << endl;
        return;
    }

    string eilute;

    getline(meniuFailas, eilute);

    while (getline(meniuFailas, eilute)) {
        stringstream duomenys(eilute);

        menuItemType patiekalas;

        getline(duomenys, patiekalas.menuItem, ',');
        duomenys >> patiekalas.menuPrice;

        menuList.push_back(patiekalas);
    }

    meniuFailas.close();
}

void showMenu() {
    cout << "\nSveiki atvyke i restorana!\n\n";

    cout << "PUSRYCIU MENIU:\n";

    for (int i = 0; i < menuList.size(); i++) {
        cout << i + 1 << ". "
             << menuList[i].menuItem << " - "
             << fixed << setprecision(2)
             << menuList[i].menuPrice << " EUR" << endl;
    }

    cout << "\nPasirinkite patiekalo numeri.";
    cout << "\nIveskite 0, jei norite baigti uzsakyma.\n";
}

void getOrder(vector<int>& uzsakymas, vector<int>& kiekiai) {
    int pasirinkimas = -1;
    int porcijuKiekis;

    while (pasirinkimas != 0) {
        cout << "\nPasirinkite patiekalo numeri (0 - baigti): ";
        cin >> pasirinkimas;

        if (pasirinkimas == 0) {
            break;
        }

        if (pasirinkimas < 1 || pasirinkimas > menuList.size()) {
            cout << "Neteisingas numeris! Pasirinkite nuo 1 iki "
                 << menuList.size() << ".\n";
            continue;
        }

        cout << "Iveskite porciju skaiciu: ";
        cin >> porcijuKiekis;

        while (porcijuKiekis <= 0) {
            cout << "Kiekis turi buti teigiamas! Bandykite dar karta: ";
            cin >> porcijuKiekis;
        }

        uzsakymas.push_back(pasirinkimas - 1);
        kiekiai.push_back(porcijuKiekis);
    }
}

void printCheck(vector<int> uzsakymas, vector<int> kiekiai) {
    ofstream cekioFailas("receipt.txt");

    if (!cekioFailas) {
        cout << "Nepavyko sukurti cekio failo!" << endl;
        return;
    }

    double tarpineSuma = 0;
    double mokesciai;
    double galutineSuma;

    cout << fixed << setprecision(2);
    cekioFailas << fixed << setprecision(2);

    cout << "\nSASKAITA\n\n";
    cekioFailas << "SASKAITA\n\n";

    for (int i = 0; i < uzsakymas.size(); i++) {
        int indeksas = uzsakymas[i];

        double eilutesSuma =
            menuList[indeksas].menuPrice * kiekiai[i];

        tarpineSuma += eilutesSuma;

        cout << kiekiai[i] << "  "
             << menuList[indeksas].menuItem << "  "
             << eilutesSuma << " EUR" << endl;

        cekioFailas << kiekiai[i] << "  "
                    << menuList[indeksas].menuItem << "  "
                    << eilutesSuma << " EUR" << endl;
    }

    mokesciai = tarpineSuma * 0.21;
    galutineSuma = tarpineSuma + mokesciai;

    cout << "\nTarpine suma: " << tarpineSuma << " EUR" << endl;
    cout << "Mokesciai (21%): " << mokesciai << " EUR" << endl;
    cout << "Galutine suma: " << galutineSuma << " EUR" << endl;

    cekioFailas << "\nTarpine suma: " << tarpineSuma << " EUR" << endl;
    cekioFailas << "Mokesciai (21%): " << mokesciai << " EUR" << endl;
    cekioFailas << "Galutine suma: " << galutineSuma << " EUR" << endl;

    cekioFailas.close();
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    getData();

    if (menuList.empty()) {
        return 1;
    }

    showMenu();

    vector<int> uzsakymas;
    vector<int> kiekiai;

    getOrder(uzsakymas, kiekiai);

    if (uzsakymas.empty()) {
        cout << "Uzsakymas tuscias!" << endl;
        return 0;
    }

    printCheck(uzsakymas, kiekiai);

    return 0;
}