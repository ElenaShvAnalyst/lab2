
#pragma once
#include <iostream>
#include <string>

using namespace std;

class SIGN
{
private:
    string surname;
    string name;
    string zodiac;
    int birthDate[3];

public:
    // Конструкторы
    SIGN();
    SIGN(string surname, string name, string zodiac, int day, int month, int year);
    SIGN(const SIGN& other);

    // Деструктор
    ~SIGN();

    // Методы доступа
    string getSurname() const;
    string getName() const;
    string getZodiac() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void setSurname(string surname);
    void setName(string name);
    void setZodiac(string zodiac);
    void setBirthDate(int day, int month, int year);

    // Перегрузка операторов
    SIGN& operator=(const SIGN& other);
    bool operator<(const SIGN& other) const;

    friend ostream& operator<<(ostream& out, const SIGN& person);
    friend istream& operator>>(istream& in, SIGN& person);
};
