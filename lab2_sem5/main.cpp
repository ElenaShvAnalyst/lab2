
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <stdexcept>
#include <cctype>

#include "SIGN.h"

using namespace std;

// Получение целого числа с проверкой
int readInt(const string& message) {
    while (true) {
        cout << message;

        string line;
        getline(cin, line);

        stringstream ss(line);
        int value;
        char extra;

        if (ss >> value && !(ss >> extra)) {
            return value;
        }

        cout << "Error: enter a valid integer." << endl;
    }
}

// Получение строки
string readString(const string& message) {
    cout << message;

    string value;
    getline(cin, value);

    if (value.empty()) {
        throw invalid_argument("Input cannot be empty.");
    }

    return value;
}

// Преобразование строки к нижнему регистру
string toLowerCase(string value) {
    for (char& symbol : value) {
        symbol = static_cast<char>(
            tolower(static_cast<unsigned char>(symbol))
            );
    }

    return value;
}

// Динамический массив записей
SIGN* people = nullptr;
int peopleCount = 0;

// Сортировка записей по дате рождения
void sortPeople() {
    for (int i = 1; i < peopleCount; i++) {
        SIGN key(people[i]);

        int j = i - 1;

        while (j >= 0 && key < people[j]) {
            people[j + 1] = people[j];
            j--;
        }

        people[j + 1] = key;
    }
}

// Добавление записи на указанную позицию
void insertPerson(int position) {
    if (position < 1 || position > peopleCount + 1) {
        throw out_of_range("Invalid position.");
    }

    SIGN newPerson;

    cin >> newPerson;

    if (!cin) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        throw invalid_argument("Incorrect person data.");
    }

    // Создаем новый динамический массив
    SIGN* newArray = new SIGN[peopleCount + 1];

    int newIndex = position - 1;

    for (int i = 0; i < newIndex; i++) {
        newArray[i] = people[i];
    }

    newArray[newIndex] = newPerson;

    for (int i = newIndex; i < peopleCount; i++) {
        newArray[i + 1] = people[i];
    }

    // Освобождаем старую память
    delete[] people;

    people = newArray;
    peopleCount++;

    // Сортируем после добавления
    sortPeople();

    cout << "Person added successfully." << endl;
}

// Добавление в конец
void addPerson() {
    insertPerson(peopleCount + 1);
}

// Вывод всех записей
void displayPeople() {
    if (peopleCount == 0) {
        cout << "The list is empty." << endl;
        return;
    }

    cout << "\n===== ALL RECORDS =====\n";

    for (int i = 0; i < peopleCount; i++) {
        cout << "\nRecord #" << i + 1 << endl;
        cout << people[i] << endl;
    }
}

// Поиск людей по знаку зодиака
void searchByZodiac() {
    if (peopleCount == 0) {
        cout << "The list is empty." << endl;
        return;
    }

    string zodiac = readString("Enter zodiac sign: ");

    bool found = false;

    cout << "\n===== SEARCH RESULTS =====\n";

    for (int i = 0; i < peopleCount; i++) {
        if (toLowerCase(people[i].getZodiacSign()) ==
            toLowerCase(zodiac)) {

            cout << "\nSurname: " << people[i].getSurname() << endl;
            cout << "Name: " << people[i].getName() << endl;
            cout << "Zodiac sign: " << people[i].getZodiacSign() << endl;

            cout << "Birth date: "
                << people[i].getDay() << "."
                << people[i].getMonth() << "."
                << people[i].getYear() << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "No people found with this zodiac sign." << endl;
    }
}

// Редактирование записи
void editPerson() {
    if (peopleCount == 0) {
        cout << "The list is empty." << endl;
        return;
    }

    displayPeople();

    int position = readInt("Enter record number to edit: ");

    if (position < 1 || position > peopleCount) {
        throw out_of_range("Record not found.");
    }

    SIGN& person = people[position - 1];

    cout << "\n1. Edit surname" << endl;
    cout << "2. Edit first name" << endl;
    cout << "3. Edit zodiac sign" << endl;
    cout << "4. Edit birth date" << endl;

    int choice = readInt("Choose field: ");

    switch (choice) {
    case 1:
        person.setSurname(readString("Enter new surname: "));
        break;

    case 2:
        person.setName(readString("Enter new first name: "));
        break;

    case 3:
        person.setZodiacSign(readString("Enter new zodiac sign: "));
        break;

    case 4: {
        int day = readInt("Enter day: ");
        int month = readInt("Enter month: ");
        int year = readInt("Enter year: ");

        person.setBirthDate(day, month, year);
        break;
    }

    default:
        throw invalid_argument("Incorrect field number.");
    }

    sortPeople();

    cout << "Record updated successfully." << endl;
}

// Удаление записи
void deletePerson() {
    if (peopleCount == 0) {
        cout << "The list is empty." << endl;
        return;
    }

    displayPeople();

    int position = readInt("Enter record number to delete: ");

    if (position < 1 || position > peopleCount) {
        throw out_of_range("Record not found.");
    }

    SIGN* newArray = nullptr;

    if (peopleCount > 1) {
        newArray = new SIGN[peopleCount - 1];

        int newIndex = 0;

        for (int i = 0; i < peopleCount; i++) {
            if (i != position - 1) {
                newArray[newIndex] = people[i];
                newIndex++;
            }
        }
    }

    delete[] people;

    people = newArray;
    peopleCount--;

    cout << "Record deleted successfully." << endl;
}

// Обработка предложений в текстовом файле
void printSentences(const string& text, char requiredMark) {
    size_t start = 0;

    for (size_t i = 0; i < text.length(); i++) {

        if (text[i] == '.' || text[i] == '?' || text[i] == '!') {

            string sentence = text.substr(start, i - start + 1);

            // Удаляем пробелы в начале и конце предложения
            size_t first = sentence.find_first_not_of(" \t\n\r");

            if (first != string::npos) {
                sentence.erase(0, first);
            }

            size_t last = sentence.find_last_not_of(" \t\n\r");

            if (last != string::npos) {
                sentence.erase(last + 1);
            }

            if (!sentence.empty() &&
                sentence.back() == requiredMark) {
                cout << sentence << endl;
            }

            start = i + 1;
        }
    }
}

// Чтение и обработка файла
void processTextFile() {
    string fileName = readString("Enter file name: ");

    ifstream file(fileName);

    if (!file.is_open()) {
        throw runtime_error("Unable to open the file.");
    }

    // Считываем весь текст из файла
    stringstream buffer;
    buffer << file.rdbuf();

    string text = buffer.str();

    file.close();

    if (text.empty()) {
        cout << "The file is empty." << endl;
        return;
    }

    cout << "\n===== QUESTION SENTENCES =====\n";

    printSentences(text, '?');

    cout << "\n===== EXCLAMATORY SENTENCES =====\n";

    printSentences(text, '!');

    cout << "\nText processing completed." << endl;
}

// Главное меню
void showMenu() {
    cout << "\n========== MAIN MENU ==========\n";
    cout << "1. Add a new record" << endl;
    cout << "2. Insert a record at a position" << endl;
    cout << "3. Edit a record" << endl;
    cout << "4. Delete a record" << endl;
    cout << "5. Display all records" << endl;
    cout << "6. Search by zodiac sign" << endl;
    cout << "7. Sort records by birth date" << endl;
    cout << "8. Process a text file" << endl;
    cout << "0. Exit" << endl;
    cout << "===============================\n";
}

// Главная функция
int main() {
    cout << "===== LABORATORY WORK #2 =====" << endl;
    cout << "SIGN DATABASE" << endl;

    bool running = true;

    while (running) {
        try {
            showMenu();

            int choice = readInt("Enter your choice: ");

            switch (choice) {

            case 1:
                addPerson();
                break;

            case 2: {
                int position = readInt("Enter insertion position: ");
                insertPerson(position);
                break;
            }

            case 3:
                editPerson();
                break;

            case 4:
                deletePerson();
                break;

            case 5:
                displayPeople();
                break;

            case 6:
                searchByZodiac();
                break;

            case 7:
                sortPeople();
                cout << "Records sorted successfully." << endl;
                break;

            case 8:
                processTextFile();
                break;

            case 0:
                running = false;
                cout << "Exiting the program..." << endl;
                break;

            default:
                cout << "Error: incorrect menu option." << endl;
            }
        }
        catch (const exception& error) {
            cout << "\nException: " << error.what() << endl;
        }
    }

    // Освобождение динамической памяти
    delete[] people;
    people = nullptr;
    peopleCount = 0;

    cout << "Program finished successfully." << endl;

    return 0;
}
