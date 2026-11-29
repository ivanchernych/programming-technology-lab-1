#include <iostream>
#include <iomanip>
#include "Menu.h"
#include "MyException.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    cout << fixed << setprecision(2);

    try {
        Menu menu;
        menu.run();
    } catch (const MyException& e) {
        cout << e << endl;
        return 1;
    }
    return 0;
}
