#include "BookStore.h"
#include "Book.h"
#include "Textbook.h"
#include "Stationery.h"
#include "MyException.h"
#include <fstream>
#include <iomanip>

using namespace std;

BookStore::BookStore() : items(new BaseProduct*[4]), count(0), capacity(4) {
    cout << "[BookStore] Вызван конструктор без параметров" << endl;
}

BookStore::BookStore(int capacity) : items(nullptr), count(0), capacity(capacity) {
    cout << "[BookStore] Вызван конструктор с параметрами" << endl;
    if (capacity <= 0)
        throw MyException("Начальная вместимость хранилища должна быть положительной", 9);
    items = new BaseProduct*[capacity];
}

BookStore::BookStore(const BookStore& other)
    : items(new BaseProduct*[other.capacity]), count(0), capacity(other.capacity) {
    cout << "[BookStore] Вызван конструктор копирования" << endl;
    for (int i = 0; i < other.count; i++) {
        items[i] = other.items[i]->clone();
        count++;
    }
}

BookStore::~BookStore() {
    cout << "[BookStore] Вызван деструктор" << endl;
    for (int i = 0; i < count; i++)
        delete items[i];
    delete[] items;
}

int BookStore::getCount() const { return count; }
int BookStore::getCapacity() const { return capacity; }

void BookStore::grow() {
    int newCapacity = capacity * 2;
    BaseProduct** newItems = new BaseProduct*[newCapacity];
    for (int i = 0; i < count; i++)
        newItems[i] = items[i];
    delete[] items;
    items = newItems;
    capacity = newCapacity;
}

void BookStore::swapWith(BookStore& other) {
    BaseProduct** ti = items; items = other.items; other.items = ti;
    int tc = count; count = other.count; other.count = tc;
    int tcap = capacity; capacity = other.capacity; other.capacity = tcap;
}

void BookStore::add(BaseProduct* product) {
    if (product == nullptr)
        throw MyException("Попытка добавить пустой указатель в хранилище", 12);
    if (count == capacity)
        grow();
    items[count++] = product;
}

void BookStore::remove(int index) {
    if (index < 0 || index >= count)
        throw MyException("Нет товара с номером " + to_string(index) + " (в хранилище " +
                          to_string(count) + " шт.)", 13);
    delete items[index];
    for (int i = index; i < count - 1; i++)
        items[i] = items[i + 1];
    count--;
}

BaseProduct* BookStore::get(int index) const {
    if (index < 0 || index >= count)
        throw MyException("Нет товара с номером " + to_string(index) + " (в хранилище " +
                          to_string(count) + " шт.)", 13);
    return items[index];
}

void BookStore::clear() {
    for (int i = 0; i < count; i++)
        delete items[i];
    count = 0;
}

int BookStore::printAll(ostream& os) const {
    for (int i = 0; i < count; i++)
        os << "[" << i << "] " << *items[i] << "\n";
    return count;
}

int BookStore::printByTag(ostream& os, const string& tag) const {
    int printed = 0;
    for (int i = 0; i < count; i++) {
        if (items[i]->getTag() == tag) {
            os << "[" << i << "] " << *items[i] << "\n";
            printed++;
        }
    }
    return printed;
}

BaseProduct* BookStore::createByTag(const string& tag) {
    if (tag == "BOOK") return new Book();
    if (tag == "TEXTBOOK") return new Textbook();
    if (tag == "STATIONERY") return new Stationery();
    throw MyException("Неизвестный тип товара в файле: \"" + tag + "\"", 14);
}

void BookStore::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out)
        throw MyException("Не удалось открыть файл для записи: " + filename, 10);
    out << fixed << setprecision(2);
    out << count << "\n";
    for (int i = 0; i < count; i++) {
        out << items[i]->getTag() << "\n";
        items[i]->save(out);
    }
    if (!out)
        throw MyException("Ошибка записи в файл: " + filename, 15);
}

void BookStore::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in)
        throw MyException("Не удалось открыть файл для чтения: " + filename, 10);
    int n = BaseProduct::parseInt(BaseProduct::readLineFrom(in));
    if (n < 0 || n > 100000)
        throw MyException("Некорректное количество товаров в файле: " + to_string(n), 16);

    // Читаем во временное хранилище: при ошибке текущее содержимое не теряется
    BookStore tmp(n > 4 ? n : 4);
    for (int i = 0; i < n; i++) {
        BaseProduct* p = createByTag(BaseProduct::readLineFrom(in));
        try {
            p->load(in);
        } catch (...) {
            delete p;
            throw;
        }
        tmp.add(p);
    }
    swapWith(tmp);
}

BookStore& BookStore::operator=(const BookStore& other) {
    if (this != &other) {
        BookStore tmp(other);
        swapWith(tmp);
    }
    return *this;
}

BookStore& BookStore::operator+=(BaseProduct* product) {
    add(product);
    return *this;
}

BaseProduct* BookStore::operator[](int index) const { return get(index); }

ostream& operator<<(ostream& os, const BookStore& store) {
    if (store.printAll(os) == 0)
        os << "Книжный магазин пуст\n";
    return os;
}
