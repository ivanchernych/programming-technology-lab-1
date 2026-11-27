#ifndef TEXTBOOK_H
#define TEXTBOOK_H

#include "BaseProduct.h"

// Учебник: название, автор, год выпуска, учебное заведение, год обучения, объем страниц, стоимость
class Textbook : public BaseProduct {
private:
    std::string title;
    std::string author;
    int year;
    std::string institution;
    int studyYear;
    int pages;

public:
    Textbook();
    Textbook(const std::string& title, const std::string& author, int year,
             const std::string& institution, int studyYear, int pages, double price);
    Textbook(const Textbook& other);
    ~Textbook();

    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    int getYear() const;
    const std::string& getInstitution() const;
    int getStudyYear() const;
    int getPages() const;

    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setYear(int year);
    void setInstitution(const std::string& institution);
    void setStudyYear(int studyYear);
    void setPages(int pages);

    std::string getTag() const override;
    std::string getTypeName() const override;
    void print(std::ostream& os) const override;
    void inputFromConsole() override;
    void edit() override;
    void save(std::ostream& os) const override;
    void load(std::istream& is) override;
    BaseProduct* clone() const override;

    Textbook& operator=(const Textbook& other);
    bool operator==(const Textbook& other) const;
};

#endif
