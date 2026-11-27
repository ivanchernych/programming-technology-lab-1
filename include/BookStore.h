#ifndef BOOKSTORE_H
#define BOOKSTORE_H

#include "BaseProduct.h"

// Класс-хранитель (Keeper): контейнер для объектов-наследников BaseProduct.
// Хранит динамический массив указателей на товары (без STL-контейнеров).
class BookStore {
private:
    BaseProduct** items;
    int count;
    int capacity;

    void grow();
    void swapWith(BookStore& other);
    static BaseProduct* createByTag(const std::string& tag);

public:
    BookStore();
    BookStore(int capacity);
    BookStore(const BookStore& other);
    ~BookStore();

    int getCount() const;
    int getCapacity() const;

    void add(BaseProduct* product);   // хранитель берет объект во владение
    void remove(int index);
    BaseProduct* get(int index) const;
    void clear();

    int printAll(std::ostream& os) const;
    int printByTag(std::ostream& os, const std::string& tag) const;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    BookStore& operator=(const BookStore& other);
    BookStore& operator+=(BaseProduct* product);
    BaseProduct* operator[](int index) const;
};

std::ostream& operator<<(std::ostream& os, const BookStore& store);

#endif
