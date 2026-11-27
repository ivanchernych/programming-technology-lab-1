#ifndef MYEXCEPTION_H
#define MYEXCEPTION_H

#include <string>
#include <iostream>

// Класс исключения: хранит текст, поясняющий исключительную ситуацию, и код ошибки
class MyException {
private:
    std::string message;
    int code;

public:
    MyException();
    MyException(const std::string& message, int code = 0);
    MyException(const MyException& other);
    ~MyException();

    const std::string& getMessage() const;
    int getCode() const;
    void setMessage(const std::string& message);
    void setCode(int code);

    MyException& operator=(const MyException& other);
};

std::ostream& operator<<(std::ostream& os, const MyException& e);

#endif
