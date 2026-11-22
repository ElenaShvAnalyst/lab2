
#include "SIGN.h"

// Конструктор по умолчанию
SIGN::SIGN()
{
    surname = "";
    name = "";
    zodiac = "";
    birthDate[0] = 0;
    birthDate[1] = 0;
    birthDate[2] = 0;

    cout << "Default constructor called." << endl;
}

// Параметризованный конструктор
SIGN::SIGN(string surname, string name, string zodiac, int day, int month, int year)
{
    this->surname = surname;
    this->name = name;
    this->zodiac = zodiac;
    birthDate[0] = day;
    birthDate[1] = month;
    birthDate[2] = year;

    cout << "Parameterized constructor called." << endl;
}

// Конструктор копирования
SIGN::SIGN(const SIGN& other)
{
    surname = other.surname;
    name = other.name;
    zodiac = other.zodiac;

    for (int i = 0; i < 3; i++)
        birthDate[i] = other.birthDate[i];

    cout << "Copy constructor called." << endl;
}

// Деструктор
SIGN::~SIGN()
{
    cout << "Destructor called for " << surname << " " << name << "." << endl;
}

// Методы доступа
string SIGN::getSurname() const
{
    return surname;
}

string SIGN::getName() const
{
    return name;
}

string SIGN::getZodiac() const
{
    return zodiac;
}

int SIGN::getDay() const
{
    return birthDate[0];
}

int SIGN::getMonth() const
{
    return birthDate[1];
}

int SIGN::getYear() const
{
    return birthDate[2];
}

// Методы изменения данных
void SIGN::setSurname(string surname)
{
    this->surname = surname;
}

void SIGN::setName(string name)
{
    this->name = name;
}

void SIGN::setZodiac(string zodiac)
{
    this->zodiac = zodiac;
}

void SIGN::setBirthDate(int day, int month, int year)
{
    birthDate[0] = day;
    birthDate[1] = month;
    birthDate[2] = year;
}

// Оператор присваивания
SIGN& SIGN::operator=(const SIGN& other)
{
    if (this != &other)
    {
        surname = other.surname;
        name = other.name;
        zodiac = other.zodiac;

        for (int i = 0; i < 3; i++)
            birthDate[i] = other.birthDate[i];
    }

    return *this;
}

// Сравнение дат рождения
bool SIGN::operator<(const SIGN& other) const
{
    if (birthDate[2] != other.birthDate[2])
        return birthDate[2] < other.birthDate[2];

    if (birthDate[1] != other.birthDate[1])
        return birthDate[1] < other.birthDate[1];

    return birthDate[0] < other.birthDate[0];
}

// Вывод объекта
ostream& operator<<(ostream& out, const SIGN& person)
{
    out << person.surname << " "
        << person.name << " | "
        << person.zodiac << " | "
        << person.birthDate[0] << "."
        << person.birthDate[1] << "."
        << person.birthDate[2];

    return out;
}

// Ввод объекта
istream& operator>>(istream& in, SIGN& person)
{
    cout << "Enter surname: ";
    in >> person.surname;

    cout << "Enter name: ";
    in >> person.name;

    cout << "Enter zodiac sign: ";
    in >> person.zodiac;

    int day, month, year;

    cout << "Enter birth day: ";
    in >> day;

    cout << "Enter birth month: ";
    in >> month;

    cout << "Enter birth year: ";
    in >> year;

    person.setBirthDate(day, month, year);

    return in;
}
