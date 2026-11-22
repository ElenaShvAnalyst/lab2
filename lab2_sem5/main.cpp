
#include "SIGN.h"

// Вывод всех записей
void displayPeople(const SIGN* people, int size)
{
    if (size == 0)
    {
        cout << "The list is empty." << endl;
        return;
    }

    cout << "\n--- PEOPLE LIST ---" << endl;

    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ". " << people[i] << endl;
    }
}

// Добавление записи
void addPerson(SIGN*& people, int& size, int& capacity)
{
    // При необходимости увеличиваем вместимость массива
    if (size == capacity)
    {
        int newCapacity = (capacity == 0) ? 2 : capacity * 2;
        SIGN* newPeople = new SIGN[newCapacity];

        for (int i = 0; i < size; i++)
            newPeople[i] = people[i];

        delete[] people;
        people = newPeople;
        capacity = newCapacity;
    }

    cout << "\nEnter information about a new person:" << endl;
    cin >> people[size];

    size++;

    cout << "Person added successfully." << endl;
}

// Редактирование записи
void editPerson(SIGN* people, int size)
{
    if (size == 0)
    {
        cout << "The list is empty." << endl;
        return;
    }

    displayPeople(people, size);

    int index;
    cout << "Enter record number to edit: ";
    cin >> index;

    if (index < 1 || index > size)
    {
        cout << "Invalid record number." << endl;
        return;
    }

    cout << "\nEnter new information:" << endl;
    cin >> people[index - 1];

    cout << "Record updated successfully." << endl;
}

// Удаление записи
void deletePerson(SIGN*& people, int& size, int& capacity)
{
    if (size == 0)
    {
        cout << "The list is empty." << endl;
        return;
    }

    displayPeople(people, size);

    int index;
    cout << "Enter record number to delete: ";
    cin >> index;

    if (index < 1 || index > size)
    {
        cout << "Invalid record number." << endl;
        return;
    }

    for (int i = index - 1; i < size - 1; i++)
        people[i] = people[i + 1];

    size--;

    cout << "Record deleted successfully." << endl;
}

// Сортировка по дате рождения
void sortPeople(SIGN* people, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (people[j + 1] < people[j])
            {
                SIGN temp = people[j];
                people[j] = people[j + 1];
                people[j + 1] = temp;
            }
        }
    }

    cout << "Records sorted by birth date." << endl;
}

// Поиск по знаку зодиака
void searchByZodiac(const SIGN* people, int size)
{
    if (size == 0)
    {
        cout << "The list is empty." << endl;
        return;
    }

    string zodiac;
    cout << "Enter zodiac sign to search: ";
    cin >> zodiac;

    bool found = false;

    cout << "\n--- SEARCH RESULTS ---" << endl;

    for (int i = 0; i < size; i++)
    {
        if (people[i].getZodiac() == zodiac)
        {
            cout << people[i] << endl;
            found = true;
        }
    }

    if (!found)
        cout << "No people with this zodiac sign were found." << endl;
}

// Главное меню
int main()
{
    SIGN* people = nullptr;
    int size = 0;
    int capacity = 0;
    int choice;

    do
    {
        cout << "\n========== MENU ==========" << endl;
        cout << "1. Add person" << endl;
        cout << "2. Display all records" << endl;
        cout << "3. Edit record" << endl;
        cout << "4. Delete record" << endl;
        cout << "5. Sort by birth date" << endl;
        cout << "6. Search by zodiac sign" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose an option: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            addPerson(people, size, capacity);
            break;

        case 2:
            displayPeople(people, size);
            break;

        case 3:
            editPerson(people, size);
            break;

        case 4:
            deletePerson(people, size, capacity);
            break;

        case 5:
            sortPeople(people, size);
            break;

        case 6:
            searchByZodiac(people, size);
            break;

        case 0:
            cout << "Exiting program." << endl;
            break;

        default:
            cout << "Invalid menu option." << endl;
        }

    } while (choice != 0);

    delete[] people;
    people = nullptr;

    return 0;
}
