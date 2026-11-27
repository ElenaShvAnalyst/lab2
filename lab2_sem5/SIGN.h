
#ifndef SIGN_H
#define SIGN_H

#include <iostream>
#include <string>

class SIGN {
private:
    // Закрытые поля класса
    std::string surname;
    std::string name;
    std::string zodiacSign;

    // Массив из трех чисел: день, месяц, год
    int birthDate[3];

public:
    // Конструктор без параметров
    SIGN();

    // Конструктор с параметрами
    SIGN(const std::string& surname,
        const std::string& name,
        const std::string& zodiacSign,
        int day, int month, int year);

    // Конструктор копирования
    SIGN(const SIGN& other);

    // Деструктор
    ~SIGN();

    // Оператор присваивания
    SIGN& operator=(const SIGN& other);

    // Методы получения значений
    std::string getSurname() const;
    std::string getName() const;
    std::string getZodiacSign() const;

    int getDay() const;
    int getMonth() const;
    int getYear() const;

    // Методы установки значений
    void setSurname(const std::string& value);
    void setName(const std::string& value);
    void setZodiacSign(const std::string& value);

    void setBirthDate(int day, int month, int year);

    // Перегрузка операторов ввода и вывода
    friend std::istream& operator>>(std::istream& in, SIGN& person);
    friend std::ostream& operator<<(std::ostream& out, const SIGN& person);

    // Сравнение дат рождения
    bool operator<(const SIGN& other) const;
};

#endif
