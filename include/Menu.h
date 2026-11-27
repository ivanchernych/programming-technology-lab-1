#ifndef MENU_H
#define MENU_H

#include "BookStore.h"

// Пользовательское меню: все данные вводятся с клавиатуры
class Menu {
private:
    BookStore store;

    void printMainMenu() const;
    void printProductMenu(const std::string& title) const;
    void productMenu(const std::string& tag, const std::string& title);

    void addProduct(const std::string& tag);
    void removeProduct(const std::string& tag);
    void editProduct(const std::string& tag);
    void showProducts(const std::string& tag);
    int chooseProductIndex(const std::string& tag);

    void saveStore();
    void loadStore();

public:
    Menu();
    Menu(const BookStore& store);
    Menu(const Menu& other);
    ~Menu();

    void run();
};

#endif
