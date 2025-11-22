#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Employee {
    string surname;
    string initials;
    string position;
    int hireYear;
    double salary;
};


void addEmployee(Employee *&arr, int &size);
void deleteEmployee(Employee *&arr, int &size);
void editEmployee(Employee *arr, int size);
void printEmployees(const Employee *arr, int size);
void findBySurname(const Employee *arr, int size);

void sortBySurname(Employee *arr, int size);
void sortBySalary(Employee *arr, int size);
void sortByHireYear(Employee *arr, int size);


bool loadFromFile(Employee *&arr, int &size, const string &filename);
bool saveToFile(const Employee *arr, int size, const string &filename);

int menu();
int chooseSortMenu();


int main() {
    Employee *employees = nullptr;
    int size = 0;

    while (true) {
        switch (menu()) {

        case 1: addEmployee(employees, size); break;
        case 2: deleteEmployee(employees, size); break;
        case 3: editEmployee(employees, size); break;
        case 4: {
            int s = chooseSortMenu();
            if (s == 1) sortBySurname(employees, size);
            else if (s == 2) sortBySalary(employees, size);
            else if (s == 3) sortByHireYear(employees, size);
            break;
        }
        case 5: printEmployees(employees, size); break;
        case 6: findBySurname(employees, size); break;

        case 7: {
            string filename;
            cout << "Введіть ім'я файлу для зчитування: ";
            cin >> filename;
            if (loadFromFile(employees, size, filename))
                cout << "Файл успішно зчитано.\n";
            else
                cout << "Помилка відкриття файлу.\n";
            break;
        }
        case 8: {
            string filename;
            cout << "Введіть ім'я файлу для запису: ";
            cin >> filename;
            if (saveToFile(employees, size, filename))
                cout << "Дані успішно збережено.\n";
            else
                cout << "Помилка запису у файл.\n";
            break;
        }

        case 9:
            delete [] employees;
            return 0;

        default: cout << "Неправильний вибір!\n";
        }
    }
}


int menu() {
    cout << "\n===== М Е Н Ю =====\n";
    cout << "1. Додати службовця\n";
    cout << "2. Видалити службовця\n";
    cout << "3. Редагувати службовця\n";
    cout << "4. Сортувати\n";
    cout << "5. Вивести список\n";
    cout << "6. Пошук за прізвищем\n";
    cout << "7. Зчитати з файлу\n";
    cout << "8. Записати у файл\n";
    cout << "9. Вихід\n";
    cout << "Ваш вибір: ";
    int c;
    cin >> c;
    return c;
}

int chooseSortMenu() {
    cout << "\nСортування:\n";
    cout << "1. За прізвищем\n";
    cout << "2. За окладом\n";
    cout << "3. За роком прийому\n";
    cout << "Ваш вибір: ";
    int c;
    cin >> c;
    return c;
}


void addEmployee(Employee *&arr, int &size) {
    Employee *newArr = new Employee[size + 1];

    for (int i = 0; i < size; i++)
        newArr[i] = arr[i];

    cout << "Прізвище: ";
    cin >> newArr[size].surname;
    cout << "Ініціали: ";
    cin >> newArr[size].initials;
    cout << "Посада: ";
    cin >> newArr[size].position;
    cout << "Рік прийому: ";
    cin >> newArr[size].hireYear;
    cout << "Оклад: ";
    cin >> newArr[size].salary;

    delete[] arr;
    arr = newArr;
    size++;
}

void deleteEmployee(Employee *&arr, int &size) {
    if (size == 0) {
        cout << "Список порожній.\n";
        return;
    }

    int index;
    cout << "Номер службовця (1.." << size << "): ";
    cin >> index;

    if (index < 1 || index > size) {
        cout << "Немає такого номеру.\n";
        return;
    }
    index--;

    Employee *newArr = new Employee[size - 1];

    for (int i = 0, j = 0; i < size; i++)
        if (i != index)
            newArr[j++] = arr[i];

    delete[] arr;
    arr = newArr;
    size--;
}


void editEmployee(Employee *arr, int size) {
    if (size == 0) {
        cout << "Список порожній.\n";
        return;
    }

    int index;
    cout << "Номер службовця (1.." << size << "): ";
    cin >> index;

    if (index < 1 || index > size) {
        cout << "Невірний номер.\n";
        return;
    }

    index--;
    cout << "Нове прізвище: ";
    cin >> arr[index].surname;
    cout << "Нові ініціали: ";
    cin >> arr[index].initials;
    cout << "Нова посада: ";
    cin >> arr[index].position;
    cout << "Новий рік прийому: ";
    cin >> arr[index].hireYear;
    cout << "Новий оклад: ";
    cin >> arr[index].salary;
}


void printEmployees(const Employee *arr, int size) {
    if (size == 0) {
        cout << "Список порожній.\n";
        return;
    }

    cout << "\n---- Список службовців ----\n";
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ") " << arr[i].surname << " "
             << arr[i].initials << ", " << arr[i].position
             << ", рік: " << arr[i].hireYear
             << ", оклад: " << arr[i].salary << "\n";
    }
}


void findBySurname(const Employee *arr, int size) {
    string s;
    cout << "Введіть прізвище: ";
    cin >> s;

    for (int i = 0; i < size; i++)
        if (arr[i].surname == s) {
            cout << "Знайдено: " << arr[i].surname << " "
                 << arr[i].initials << ", "
                 << arr[i].position << ", "
                 << arr[i].hireYear << ", "
                 << arr[i].salary << "\n";
            return;
        }

    cout << "Службовця не знайдено.\n";
}

void sortBySurname(Employee *arr, int size) {
    for (int i = 0; i < size - 1; i++)
        for (int j = i + 1; j < size; j++)
            if (arr[i].surname > arr[j].surname)
                swap(arr[i], arr[j]);
}

void sortBySalary(Employee *arr, int size) {
    for (int i = 0; i < size - 1; i++)
        for (int j = i + 1; j < size; j++)
            if (arr[i].salary > arr[j].salary)
                swap(arr[i], arr[j]);
}

void sortByHireYear(Employee *arr, int size) {
    for (int i = 0; i < size - 1; i++)
        for (int j = i + 1; j < size; j++)
            if (arr[i].hireYear > arr[j].hireYear)
                swap(arr[i], arr[j]);
}

// ----------------- ФАЙЛИ ------------------

bool loadFromFile(Employee *&arr, int &size, const string &filename) {
    ifstream f(filename);
    if (!f) return false;

    f >> size;
    Employee *newArr = new Employee[size];

    for (int i = 0; i < size; i++) {
        f >> newArr[i].surname
          >> newArr[i].initials
          >> newArr[i].position
          >> newArr[i].hireYear
          >> newArr[i].salary;
    }

    delete[] arr;
    arr = newArr;
    return true;
}

bool saveToFile(const Employee *arr, int size, const string &filename) {
    ofstream f(filename);
    if (!f) return false;

    f << size << "\n";
    for (int i = 0; i < size; i++) {
        f << arr[i].surname << " "
          << arr[i].initials << " "
          << arr[i].position << " "
          << arr[i].hireYear << " "
          << arr[i].salary << "\n";
    }
    return true;
}