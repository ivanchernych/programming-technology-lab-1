#include "MyException.h"

using namespace std;

MyException::MyException() : message("Неизвестная ошибка"), code(0) {
    cout << "[MyException] Вызван конструктор без параметров" << endl;
}

MyException::MyException(const string& message, int code) : message(message), code(code) {
    cout << "[MyException] Вызван конструктор с параметрами" << endl;
}

MyException::MyException(const MyException& other) : message(other.message), code(other.code) {
    cout << "[MyException] Вызван конструктор копирования" << endl;
}

MyException::~MyException() {
    cout << "[MyException] Вызван деструктор" << endl;
}

const string& MyException::getMessage() const { return message; }
int MyException::getCode() const { return code; }
void MyException::setMessage(const string& message) { this->message = message; }
void MyException::setCode(int code) { this->code = code; }

MyException& MyException::operator=(const MyException& other) {
    if (this != &other) {
        message = other.message;
        code = other.code;
    }
    return *this;
}

ostream& operator<<(ostream& os, const MyException& e) {
    os << "Ошибка #" << e.getCode() << ": " << e.getMessage();
    return os;
}
