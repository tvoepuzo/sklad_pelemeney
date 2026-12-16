#include <Windows.h> 
#pragma execution_character_set("utf-8")
#include <iostream>
#include <map>
#include <string>
#include <clocale>
using namespace std;

struct Pelmeni {
    string nazvanie;
    string proizvoditel;
    double cena;
    int kolichestvo;
};

template <typename T>
class Sklad {
private:
    map<int, T> pelimeni;
    int nomer = 1;

public:

    // Добавление товара
    void dobavit() {
        T tovar;

        cout << "Название пельменей: ";
        cin.ignore();
        getline(cin, tovar.nazvanie);

        cout << "Производитель: ";
        getline(cin, tovar.proizvoditel);

        cout << "Цена: ";
        cin >> tovar.cena;

        cout << "Количество: ";
        cin >> tovar.kolichestvo;

        pelimeni[nomer] = tovar;
        nomer++;

        cout << "Товар добавлен!\n";
    }

    // Просмотр товаров
    void pokazat() {
        for (auto it = pelimeni.begin(); it != pelimeni.end(); ++it) {
            cout << "\nID: " << it->first;
            cout << "\nНазвание: " << it->second.nazvanie;
            cout << "\nПроизводитель: " << it->second.proizvoditel;
            cout << "\nЦена: " << it->second.cena;
            cout << "\nКоличество: " << it->second.kolichestvo;
            cout << "\n-------------------\n";
        }
    }

    // Поиск товара
    typename map<int, T>::iterator nayti(int id) {
        for (auto it = pelimeni.begin(); it != pelimeni.end(); ++it) {
            if (it->first == id) {
                return it;
            }
        }

        return pelimeni.end();
    }

    // Изменение товара
    void izmenit() {
        int id;

        cout << "Введите ID: ";
        cin >> id;

        auto it = nayti(id);

        cout << "Новое название: ";
        cin.ignore();
        getline(cin, it->second.nazvanie);

        cout << "Новый производитель: ";
        getline(cin, it->second.proizvoditel);

        cout << "Новая цена: ";
        cin >> it->second.cena;

        cout << "Товар изменён!\n";
    }

    // Удаление товара
    void udalit() {
        int id;

        cout << "Введите ID: ";
        cin >> id;

        auto it = nayti(id);

        pelimeni.erase(it);

        cout << "Товар удалён!\n";
    }

    // Забрать одну упаковку
    void zabrat() {
        int id;

        cout << "Введите ID: ";
        cin >> id;

        auto it = nayti(id);

        it->second.kolichestvo--;

        cout << "Одна упаковка забрана!\n";
    }

    // Увеличить количество
    void dobavitKolichestvo() {
        int id, kolichestvo;

        cout << "Введите ID: ";
        cin >> id;

        auto it = nayti(id);

        cout << "Сколько добавить? ";
        cin >> kolichestvo;

        it->second.kolichestvo += kolichestvo;

        cout << "Количество увеличено!\n";
    }
};

int main() {
    SetConsoleCP(65001); 
    SetConsoleOutputCP(65001);

    Sklad<Pelmeni> sklad;
    int menu = -1;

    while (menu != 0) {
        cout << "\n===== СКЛАД ПЕЛЬМЕНЕЙ =====\n";
        cout << "1. Добавить товар\n";
        cout << "2. Показать товары\n";
        cout << "3. Изменить товар\n";
        cout << "4. Удалить товар\n";
        cout << "5. Забрать одну упаковку\n";
        cout << "6. Увеличить количество\n";
        cout << "0. Выход\n";

        cout << "Выберите действие: ";
        cin >> menu;

        if (menu == 1) {
            sklad.dobavit();
        }
        else if (menu == 2) {
            sklad.pokazat();
        }
        else if (menu == 3) {
            sklad.izmenit();
        }
        else if (menu == 4) {
            sklad.udalit();
        }
        else if (menu == 5) {
            sklad.zabrat();
        }
        else if (menu == 6) {
            sklad.dobavitKolichestvo();
        }
        else if (menu == 0) {
            cout << "Выход из программы!\n";
        }
    }

    return 0;
}
