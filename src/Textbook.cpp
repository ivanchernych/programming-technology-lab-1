#include "Textbook.h"
#include "MyException.h"

using namespace std;

Textbook::Textbook() : BaseProduct(), title("Без названия"), author("Неизвестен"), year(2000),
                       institution("-"), studyYear(1), pages(1) {
    cout << "[Textbook] Вызван конструктор без параметров" << endl;
}

Textbook::Textbook(const string& title, const string& author, int year,
                   const string& institution, int studyYear, int pages, double price)
    : BaseProduct(price), year(1), studyYear(1), pages(1) {
    cout << "[Textbook] Вызван конструктор с параметрами" << endl;
    setTitle(title);
    setAuthor(author);
    setYear(year);
    setInstitution(institution);
    setStudyYear(studyYear);
    setPages(pages);
}

Textbook::Textbook(const Textbook& other)
    : BaseProduct(other), title(other.title), author(other.author), year(other.year),
      institution(other.institution), studyYear(other.studyYear), pages(other.pages) {
    cout << "[Textbook] Вызван конструктор копирования" << endl;
}

Textbook::~Textbook() {
    cout << "[Textbook] Вызван деструктор (" << title << ")" << endl;
}

const string& Textbook::getTitle() const { return title; }
const string& Textbook::getAuthor() const { return author; }
int Textbook::getYear() const { return year; }
const string& Textbook::getInstitution() const { return institution; }
int Textbook::getStudyYear() const { return studyYear; }
int Textbook::getPages() const { return pages; }

void Textbook::setTitle(const string& title) { checkText(title, "Название"); this->title = title; }
void Textbook::setAuthor(const string& author) { checkText(author, "Автор"); this->author = author; }
void Textbook::setYear(int year) {
    if (year < 1 || year > 2100)
        throw MyException("Год выпуска должен быть в диапазоне 1..2100", 5);
    this->year = year;
}
void Textbook::setInstitution(const string& institution) {
    checkText(institution, "Учебное заведение");
    this->institution = institution;
}
void Textbook::setStudyYear(int studyYear) {
    if (studyYear < 1 || studyYear > 11)
        throw MyException("Год обучения должен быть в диапазоне 1..11", 8);
    this->studyYear = studyYear;
}
void Textbook::setPages(int pages) {
    if (pages <= 0)
        throw MyException("Объем страниц должен быть положительным числом", 6);
    this->pages = pages;
}

string Textbook::getTag() const { return "TEXTBOOK"; }
string Textbook::getTypeName() const { return "Учебник"; }

void Textbook::print(ostream& os) const {
    os << "Учебник: \"" << title << "\", автор: " << author << ", год: " << year
       << ", учебное заведение: " << institution << ", год обучения: " << studyYear
       << ", страниц: " << pages << ", цена: " << price;
}

void Textbook::inputFromConsole() {
    setTitle(readLine("Название: "));
    setAuthor(readLine("Автор: "));
    setYear(readInt("Год выпуска: "));
    setInstitution(readLine("Для какого учебного заведения предназначен: "));
    setStudyYear(readInt("Год обучения: "));
    setPages(readInt("Объем (страниц): "));
    setPrice(readDouble("Стоимость: "));
}

void Textbook::edit() {
    cout << "Что изменить?\n"
         << " 1. Название\n 2. Автор\n 3. Год выпуска\n 4. Учебное заведение\n"
         << " 5. Год обучения\n 6. Объем страниц\n 7. Стоимость\n 0. Отмена\n";
    int c = readInt("Ваш выбор: ");
    switch (c) {
        case 1: setTitle(readLine("Новое название: ")); break;
        case 2: setAuthor(readLine("Новый автор: ")); break;
        case 3: setYear(readInt("Новый год выпуска: ")); break;
        case 4: setInstitution(readLine("Новое учебное заведение: ")); break;
        case 5: setStudyYear(readInt("Новый год обучения: ")); break;
        case 6: setPages(readInt("Новый объем страниц: ")); break;
        case 7: setPrice(readDouble("Новая стоимость: ")); break;
        case 0: break;
        default: throw MyException("Нет такого пункта меню: " + to_string(c), 7);
    }
}

void Textbook::save(ostream& os) const {
    os << title << "\n" << author << "\n" << year << "\n" << institution << "\n"
       << studyYear << "\n" << pages << "\n" << price << "\n";
}

void Textbook::load(istream& is) {
    setTitle(readLineFrom(is));
    setAuthor(readLineFrom(is));
    setYear(parseInt(readLineFrom(is)));
    setInstitution(readLineFrom(is));
    setStudyYear(parseInt(readLineFrom(is)));
    setPages(parseInt(readLineFrom(is)));
    setPrice(parseDouble(readLineFrom(is)));
}

BaseProduct* Textbook::clone() const { return new Textbook(*this); }

Textbook& Textbook::operator=(const Textbook& other) {
    if (this != &other) {
        BaseProduct::operator=(other);
        title = other.title;
        author = other.author;
        year = other.year;
        institution = other.institution;
        studyYear = other.studyYear;
        pages = other.pages;
    }
    return *this;
}

bool Textbook::operator==(const Textbook& other) const {
    return title == other.title && author == other.author && year == other.year &&
           institution == other.institution && studyYear == other.studyYear &&
           pages == other.pages && price == other.price;
}
