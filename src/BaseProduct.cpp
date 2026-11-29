#include "BaseProduct.h"
#include "MyException.h"

using namespace std;

BaseProduct::BaseProduct() : price(0) {
    cout << "[BaseProduct] Вызван конструктор без параметров" << endl;
}

BaseProduct::BaseProduct(double price) : price(0) {
    cout << "[BaseProduct] Вызван конструктор с параметрами" << endl;
    setPrice(price);
}

BaseProduct::BaseProduct(const BaseProduct& other) : price(other.price) {
    cout << "[BaseProduct] Вызван конструктор копирования" << endl;
}

BaseProduct::~BaseProduct() {
    cout << "[BaseProduct] Вызван деструктор" << endl;
}

double BaseProduct::getPrice() const { return price; }

void BaseProduct::setPrice(double price) {
    if (price < 0)
        throw MyException("Стоимость не может быть отрицательной", 3);
    this->price = price;
}

BaseProduct& BaseProduct::operator=(const BaseProduct& other) {
    if (this != &other)
        price = other.price;
    return *this;
}

string BaseProduct::readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s))
        throw MyException("Ошибка ввода: поток ввода закрыт", 1);
    return s;
}

string BaseProduct::readLineFrom(istream& is) {
    string s;
    if (!getline(is, s))
        throw MyException("Ошибка чтения файла: неожиданный конец файла", 11);
    if (!s.empty() && s.back() == '\r')
        s.pop_back();
    return s;
}

int BaseProduct::parseInt(const string& s) {
    size_t pos = 0;
    int v = 0;
    try {
        v = stoi(s, &pos);
    } catch (...) {
        pos = 0;
    }
    if (s.empty() || pos != s.size())
        throw MyException("Введено не целое число: \"" + s + "\"", 2);
    return v;
}

double BaseProduct::parseDouble(const string& str) {
    string s = str;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] == ',') s[i] = '.';
    size_t pos = 0;
    double v = 0;
    try {
        v = stod(s, &pos);
    } catch (...) {
        pos = 0;
    }
    if (s.empty() || pos != s.size())
        throw MyException("Введено не число: \"" + str + "\"", 2);
    return v;
}

int BaseProduct::readInt(const string& prompt) { return parseInt(readLine(prompt)); }
double BaseProduct::readDouble(const string& prompt) { return parseDouble(readLine(prompt)); }

void BaseProduct::checkText(const string& value, const string& field) {
    if (value.empty())
        throw MyException("Поле \"" + field + "\" не может быть пустым", 4);
}

ostream& operator<<(ostream& os, const BaseProduct& p) {
    p.print(os);
    return os;
}
