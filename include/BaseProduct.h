#ifndef BASEPRODUCT_H
#define BASEPRODUCT_H

#include <string>
#include <iostream>

// Абстрактный базовый класс товара книжного магазина.
// Общее для всех товаров поле - стоимость.
class BaseProduct {
protected:
    double price;

public:
    BaseProduct();
    BaseProduct(double price);
    BaseProduct(const BaseProduct& other);
    virtual ~BaseProduct();

    double getPrice() const;
    void setPrice(double price);

    // Чисто виртуальные методы - реализуются в наследниках
    virtual std::string getTag() const = 0;       // метка типа для файла и фильтрации
    virtual std::string getTypeName() const = 0;  // название типа для пользователя
    virtual void print(std::ostream& os) const = 0;
    virtual void inputFromConsole() = 0;          // ввод всех полей с клавиатуры
    virtual void edit() = 0;                      // изменение выбранного поля
    virtual void save(std::ostream& os) const = 0;
    virtual void load(std::istream& is) = 0;
    virtual BaseProduct* clone() const = 0;

    BaseProduct& operator=(const BaseProduct& other);

    // Вспомогательные функции ввода и проверки
    static std::string readLine(const std::string& prompt);
    static int readInt(const std::string& prompt);
    static double readDouble(const std::string& prompt);
    static std::string readLineFrom(std::istream& is);
    static int parseInt(const std::string& s);
    static double parseDouble(const std::string& s);
    static void checkText(const std::string& value, const std::string& field);
};

std::ostream& operator<<(std::ostream& os, const BaseProduct& p);

#endif
