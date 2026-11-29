#include "Book.h"
#include "MyException.h"

using namespace std;

Book::Book() : BaseProduct(), title("Без названия"), author("Неизвестен"), year(2000),
               annotation("-"), genre("-"), pages(1) {
    cout << "[Book] Вызван конструктор без параметров" << endl;
}

Book::Book(const string& title, const string& author, int year, const string& annotation,
           const string& genre, int pages, double price)
    : BaseProduct(price), year(1), pages(1) {
    cout << "[Book] Вызван конструктор с параметрами" << endl;
    setTitle(title);
    setAuthor(author);
    setYear(year);
    setAnnotation(annotation);
    setGenre(genre);
    setPages(pages);
}

Book::Book(const Book& other)
    : BaseProduct(other), title(other.title), author(other.author), year(other.year),
      annotation(other.annotation), genre(other.genre), pages(other.pages) {
    cout << "[Book] Вызван конструктор копирования" << endl;
}

Book::~Book() {
    cout << "[Book] Вызван деструктор (" << title << ")" << endl;
}

const string& Book::getTitle() const { return title; }
const string& Book::getAuthor() const { return author; }
int Book::getYear() const { return year; }
const string& Book::getAnnotation() const { return annotation; }
const string& Book::getGenre() const { return genre; }
int Book::getPages() const { return pages; }

void Book::setTitle(const string& title) { checkText(title, "Название"); this->title = title; }
void Book::setAuthor(const string& author) { checkText(author, "Автор"); this->author = author; }
void Book::setYear(int year) {
    if (year < 1 || year > 2100)
        throw MyException("Год выпуска должен быть в диапазоне 1..2100", 5);
    this->year = year;
}
void Book::setAnnotation(const string& annotation) { checkText(annotation, "Аннотация"); this->annotation = annotation; }
void Book::setGenre(const string& genre) { checkText(genre, "Жанр"); this->genre = genre; }
void Book::setPages(int pages) {
    if (pages <= 0)
        throw MyException("Объем страниц должен быть положительным числом", 6);
    this->pages = pages;
}

string Book::getTag() const { return "BOOK"; }
string Book::getTypeName() const { return "Книга"; }

void Book::print(ostream& os) const {
    os << "Книга: \"" << title << "\", автор: " << author << ", год: " << year
       << ", жанр: " << genre << ", страниц: " << pages << ", цена: " << price
       << "\n      Аннотация: " << annotation;
}

void Book::inputFromConsole() {
    setTitle(readLine("Название: "));
    setAuthor(readLine("Автор: "));
    setYear(readInt("Год выпуска: "));
    setAnnotation(readLine("Аннотация: "));
    setGenre(readLine("Жанр: "));
    setPages(readInt("Объем (страниц): "));
    setPrice(readDouble("Стоимость: "));
}

void Book::edit() {
    cout << "Что изменить?\n"
         << " 1. Название\n 2. Автор\n 3. Год выпуска\n 4. Аннотация\n"
         << " 5. Жанр\n 6. Объем страниц\n 7. Стоимость\n 0. Отмена\n";
    int c = readInt("Ваш выбор: ");
    switch (c) {
        case 1: setTitle(readLine("Новое название: ")); break;
        case 2: setAuthor(readLine("Новый автор: ")); break;
        case 3: setYear(readInt("Новый год выпуска: ")); break;
        case 4: setAnnotation(readLine("Новая аннотация: ")); break;
        case 5: setGenre(readLine("Новый жанр: ")); break;
        case 6: setPages(readInt("Новый объем страниц: ")); break;
        case 7: setPrice(readDouble("Новая стоимость: ")); break;
        case 0: break;
        default: throw MyException("Нет такого пункта меню: " + to_string(c), 7);
    }
}

void Book::save(ostream& os) const {
    os << title << "\n" << author << "\n" << year << "\n" << annotation << "\n"
       << genre << "\n" << pages << "\n" << price << "\n";
}

void Book::load(istream& is) {
    setTitle(readLineFrom(is));
    setAuthor(readLineFrom(is));
    setYear(parseInt(readLineFrom(is)));
    setAnnotation(readLineFrom(is));
    setGenre(readLineFrom(is));
    setPages(parseInt(readLineFrom(is)));
    setPrice(parseDouble(readLineFrom(is)));
}

BaseProduct* Book::clone() const { return new Book(*this); }

Book& Book::operator=(const Book& other) {
    if (this != &other) {
        BaseProduct::operator=(other);
        title = other.title;
        author = other.author;
        year = other.year;
        annotation = other.annotation;
        genre = other.genre;
        pages = other.pages;
    }
    return *this;
}

bool Book::operator==(const Book& other) const {
    return title == other.title && author == other.author && year == other.year &&
           annotation == other.annotation && genre == other.genre &&
           pages == other.pages && price == other.price;
}
