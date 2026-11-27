#ifndef BOOK_H
#define BOOK_H

#include "BaseProduct.h"

// Книга: название, автор, год выпуска, аннотация, жанр, объем страниц, стоимость
class Book : public BaseProduct {
private:
    std::string title;
    std::string author;
    int year;
    std::string annotation;
    std::string genre;
    int pages;

public:
    Book();
    Book(const std::string& title, const std::string& author, int year,
         const std::string& annotation, const std::string& genre, int pages, double price);
    Book(const Book& other);
    ~Book();

    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    int getYear() const;
    const std::string& getAnnotation() const;
    const std::string& getGenre() const;
    int getPages() const;

    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setYear(int year);
    void setAnnotation(const std::string& annotation);
    void setGenre(const std::string& genre);
    void setPages(int pages);

    std::string getTag() const override;
    std::string getTypeName() const override;
    void print(std::ostream& os) const override;
    void inputFromConsole() override;
    void edit() override;
    void save(std::ostream& os) const override;
    void load(std::istream& is) override;
    BaseProduct* clone() const override;

    Book& operator=(const Book& other);
    bool operator==(const Book& other) const;
};

#endif
