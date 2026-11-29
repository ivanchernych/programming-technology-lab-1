#include "Menu.h"
#include "Book.h"
#include "Textbook.h"
#include "Stationery.h"
#include "MyException.h"

using namespace std;

Menu::Menu() : store() {
    cout << "[Menu] Вызван конструктор без параметров" << endl;
}

Menu::Menu(const BookStore& store) : store(store) {
    cout << "[Menu] Вызван конструктор с параметрами" << endl;
}

Menu::Menu(const Menu& other) : store(other.store) {
    cout << "[Menu] Вызван конструктор копирования" << endl;
}

Menu::~Menu() {
    cout << "[Menu] Вызван деструктор" << endl;
}

void Menu::printMainMenu() const {
    cout << "\n===== КНИЖНЫЙ МАГАЗИН =====\n"
         << "1. Книги\n"
         << "2. Учебники\n"
         << "3. Канцелярия\n"
         << "4. Показать все товары\n"
         << "5. Сохранить магазин в файл\n"
         << "6. Загрузить магазин из файла\n"
         << "0. Выход\n";
}

void Menu::printProductMenu(const string& title) const {
    cout << "\n--- " << title << " ---\n"
         << "1. Добавить\n"
         << "2. Удалить\n"
         << "3. Показать\n"
         << "4. Изменить\n"
         << "0. Назад\n";
}

void Menu::run() {
    bool working = true;
    while (working) {
        try {
            printMainMenu();
            int choice = BaseProduct::readInt("Ваш выбор: ");
            switch (choice) {
                case 1: productMenu("BOOK", "Книги"); break;
                case 2: productMenu("TEXTBOOK", "Учебники"); break;
                case 3: productMenu("STATIONERY", "Канцелярия"); break;
                case 4: cout << store; break;
                case 5: saveStore(); break;
                case 6: loadStore(); break;
                case 0: working = false; break;
                default: throw MyException("Нет такого пункта меню: " + to_string(choice), 7);
            }
        } catch (const MyException& e) {
            cout << e << endl;
            if (e.getCode() == 1) working = false;  // ввод закрыт - выходим
        }
    }
}

void Menu::productMenu(const string& tag, const string& title) {
    bool working = true;
    while (working) {
        try {
            printProductMenu(title);
            int choice = BaseProduct::readInt("Ваш выбор: ");
            switch (choice) {
                case 1: addProduct(tag); break;
                case 2: removeProduct(tag); break;
                case 3: showProducts(tag); break;
                case 4: editProduct(tag); break;
                case 0: working = false; break;
                default: throw MyException("Нет такого пункта меню: " + to_string(choice), 7);
            }
        } catch (const MyException& e) {
            cout << e << endl;
            if (e.getCode() == 1) throw;  // поток ввода закрыт - поднимаем наверх
        }
    }
}

void Menu::addProduct(const string& tag) {
    BaseProduct* p = nullptr;
    if (tag == "BOOK") p = new Book();
    else if (tag == "TEXTBOOK") p = new Textbook();
    else p = new Stationery();

    try {
        p->inputFromConsole();
        store.add(p);
    } catch (...) {
        delete p;  // ввод не удался - объект не попадает в хранилище
        throw;
    }
    cout << "Товар добавлен" << endl;
}

int Menu::chooseProductIndex(const string& tag) {
    if (store.printByTag(cout, tag) == 0)
        throw MyException("В этой категории пока нет товаров", 17);
    int index = BaseProduct::readInt("Введите номер товара (в квадратных скобках): ");
    if (store.get(index)->getTag() != tag)
        throw MyException("Товар с номером " + to_string(index) + " относится к другой категории", 18);
    return index;
}

void Menu::removeProduct(const string& tag) {
    int index = chooseProductIndex(tag);
    store.remove(index);
    cout << "Товар удален" << endl;
}

void Menu::editProduct(const string& tag) {
    int index = chooseProductIndex(tag);
    store.get(index)->edit();
}

void Menu::showProducts(const string& tag) {
    if (store.printByTag(cout, tag) == 0)
        cout << "В этой категории пока нет товаров" << endl;
}

void Menu::saveStore() {
    string name = BaseProduct::readLine("Имя файла для сохранения: ");
    BaseProduct::checkText(name, "Имя файла");
    store.saveToFile(name);
    cout << "Магазин сохранен в файл " << name << endl;
}

void Menu::loadStore() {
    string name = BaseProduct::readLine("Имя файла для загрузки: ");
    BaseProduct::checkText(name, "Имя файла");
    store.loadFromFile(name);
    cout << "Магазин загружен из файла " << name << endl;
}
