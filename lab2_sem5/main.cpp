
#include <iostream>
#include "SIGN.h"

using namespace std;

int main() {
    cout << "===== LABORATORY WORK #2 =====" << endl;
    cout << "SIGN DATABASE" << endl;

    // Создание объекта
    SIGN person;

    // Ввод информации
    cout << "\nEnter person information:" << endl;
    cin >> person;

    // Вывод информации
    cout << "\n===== PERSON INFORMATION =====" << endl;
    cout << person;

    cout << "\nProgram finished." << endl;

    return 0;
}
