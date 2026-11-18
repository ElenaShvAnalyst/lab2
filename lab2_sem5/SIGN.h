
#ifndef SIGN_H
#define SIGN_H

#include <iostream>
#include <string>

class SIGN {
private:
    // Основные данные о человеке
    std::string surname;
    std::string name;
    std::string zodiacSign;

    // День, месяц и год рождения
    int birthDate[3];

public:
    // Конструкторы
    SIGN();
    SIGN(const std::string& surname,
        const std::string& name,
        const std::string& zodiacSign,
        int day, int month, int year);

    SIGN(const SIGN& other);

    // Деструктор
    ~SIGN();

    // Методы получения данных
    std::string getSurname() const;
    std::string getName() const;
    std::string getZodiacSign() const;

    int getDay() const;
    int getMonth() const;
    int getYear() const;

    // Методы изменения данных
    void setSurname(const std::string& value);
    void setName(const std::string& value);
    void setZodiacSign(const std::string& value);
    void setBirthDate(int day, int month, int year);

    // Перегрузка операторов
    friend std::istream& operator>>(std::istream& in, SIGN& person);
    friend std::ostream& operator<<(std::ostream& out, const SIGN& person);

    SIGN& operator=(const SIGN& other);
    bool operator<(const SIGN& other) const;
};

#endif

