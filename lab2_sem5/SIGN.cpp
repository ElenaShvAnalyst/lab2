
#include "SIGN.h"
#include <stdexcept>

// Конструктор без параметров
SIGN::SIGN() {
    surname = "Unknown";
    name = "Unknown";
    zodiacSign = "Unknown";

    birthDate[0] = 1;
    birthDate[1] = 1;
    birthDate[2] = 2000;

    std::cout << "Default constructor called." << std::endl;
}

// Конструктор с параметрами
SIGN::SIGN(const std::string& surname,
    const std::string& name,
    const std::string& zodiacSign,
    int day, int month, int year) {

    this->surname = surname;
    this->name = name;
    this->zodiacSign = zodiacSign;

    setBirthDate(day, month, year);

    std::cout << "Parameterized constructor called." << std::endl;
}

// Конструктор копирования
SIGN::SIGN(const SIGN& other) {
    surname = other.surname;
    name = other.name;
    zodiacSign = other.zodiacSign;

    for (int i = 0; i < 3; i++) {
        birthDate[i] = other.birthDate[i];
    }

    std::cout << "Copy constructor called." << std::endl;
}

// Деструктор
SIGN::~SIGN() {
    std::cout << "Destructor called for "
        << surname << std::endl;
}

// Оператор присваивания
SIGN& SIGN::operator=(const SIGN& other) {
    if (this != &other) {
        surname = other.surname;
        name = other.name;
        zodiacSign = other.zodiacSign;

        for (int i = 0; i < 3; i++) {
            birthDate[i] = other.birthDate[i];
        }
    }

    return *this;
}

// Методы получения данных
std::string SIGN::getSurname() const {
    return surname;
}

std::string SIGN::getName() const {
    return name;
}

std::string SIGN::getZodiacSign() const {
    return zodiacSign;
}

int SIGN::getDay() const {
    return birthDate[0];
}

int SIGN::getMonth() const {
    return birthDate[1];
}

int SIGN::getYear() const {
    return birthDate[2];
}

// Методы изменения данных
void SIGN::setSurname(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Surname cannot be empty.");
    }

    surname = value;
}

void SIGN::setName(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Name cannot be empty.");
    }

    name = value;
}

void SIGN::setZodiacSign(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Zodiac sign cannot be empty.");
    }

    zodiacSign = value;
}

// Проверка и установка даты рождения
void SIGN::setBirthDate(int day, int month, int year) {
    if (year < 1 || month < 1 || month > 12 ||
        day < 1 || day > 31) {
        throw std::invalid_argument("Invalid birth date.");
    }

    birthDate[0] = day;
    birthDate[1] = month;
    birthDate[2] = year;
}

// Оператор ввода
std::istream& operator>>(std::istream& in, SIGN& person) {
    std::cout << "Enter surname: ";
    std::getline(in >> std::ws, person.surname);

    std::cout << "Enter first name: ";
    std::getline(in >> std::ws, person.name);

    std::cout << "Enter zodiac sign: ";
    std::getline(in >> std::ws, person.zodiacSign);

    std::cout << "Enter birth date (day month year): ";

    int day, month, year;
    in >> day >> month >> year;

    if (in) {
        person.setBirthDate(day, month, year);
    }

    return in;
}

// Оператор вывода
std::ostream& operator<<(std::ostream& out, const SIGN& person) {
    out << "Surname: " << person.surname << std::endl;
    out << "Name: " << person.name << std::endl;
    out << "Zodiac sign: " << person.zodiacSign << std::endl;

    out << "Birth date: "
        << person.birthDate[0] << "."
        << person.birthDate[1] << "."
        << person.birthDate[2] << std::endl;

    return out;
}

// Сравнение дат рождения
bool SIGN::operator<(const SIGN& other) const {
    if (birthDate[2] != other.birthDate[2]) {
        return birthDate[2] < other.birthDate[2];
    }

    if (birthDate[1] != other.birthDate[1]) {
        return birthDate[1] < other.birthDate[1];
    }

    return birthDate[0] < other.birthDate[0];
}
