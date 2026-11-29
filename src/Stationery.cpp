#include "Stationery.h"
#include "MyException.h"

using namespace std;

Stationery::Stationery() : BaseProduct(), type("Без типа"), color("-"), purpose("-") {
    cout << "[Stationery] Вызван конструктор без параметров" << endl;
}

Stationery::Stationery(const string& type, const string& color, const string& purpose, double price)
    : BaseProduct(price) {
    cout << "[Stationery] Вызван конструктор с параметрами" << endl;
    setType(type);
    setColor(color);
    setPurpose(purpose);
}

Stationery::Stationery(const Stationery& other)
    : BaseProduct(other), type(other.type), color(other.color), purpose(other.purpose) {
    cout << "[Stationery] Вызван конструктор копирования" << endl;
}

Stationery::~Stationery() {
    cout << "[Stationery] Вызван деструктор (" << type << ")" << endl;
}

const string& Stationery::getType() const { return type; }
const string& Stationery::getColor() const { return color; }
const string& Stationery::getPurpose() const { return purpose; }

void Stationery::setType(const string& type) { checkText(type, "Тип канцелярии"); this->type = type; }
void Stationery::setColor(const string& color) { checkText(color, "Цвет"); this->color = color; }
void Stationery::setPurpose(const string& purpose) { checkText(purpose, "Назначение"); this->purpose = purpose; }

string Stationery::getTag() const { return "STATIONERY"; }
string Stationery::getTypeName() const { return "Канцелярия"; }

void Stationery::print(ostream& os) const {
    os << "Канцелярия: " << type << ", цвет: " << color << ", назначение: " << purpose
       << ", цена: " << price;
}

void Stationery::inputFromConsole() {
    setType(readLine("Тип канцелярии: "));
    setColor(readLine("Цвет: "));
    setPurpose(readLine("Назначение: "));
    setPrice(readDouble("Стоимость: "));
}

void Stationery::edit() {
    cout << "Что изменить?\n"
         << " 1. Тип\n 2. Цвет\n 3. Назначение\n 4. Стоимость\n 0. Отмена\n";
    int c = readInt("Ваш выбор: ");
    switch (c) {
        case 1: setType(readLine("Новый тип: ")); break;
        case 2: setColor(readLine("Новый цвет: ")); break;
        case 3: setPurpose(readLine("Новое назначение: ")); break;
        case 4: setPrice(readDouble("Новая стоимость: ")); break;
        case 0: break;
        default: throw MyException("Нет такого пункта меню: " + to_string(c), 7);
    }
}

void Stationery::save(ostream& os) const {
    os << type << "\n" << color << "\n" << purpose << "\n" << price << "\n";
}

void Stationery::load(istream& is) {
    setType(readLineFrom(is));
    setColor(readLineFrom(is));
    setPurpose(readLineFrom(is));
    setPrice(parseDouble(readLineFrom(is)));
}

BaseProduct* Stationery::clone() const { return new Stationery(*this); }

Stationery& Stationery::operator=(const Stationery& other) {
    if (this != &other) {
        BaseProduct::operator=(other);
        type = other.type;
        color = other.color;
        purpose = other.purpose;
    }
    return *this;
}

bool Stationery::operator==(const Stationery& other) const {
    return type == other.type && color == other.color && purpose == other.purpose &&
           price == other.price;
}
