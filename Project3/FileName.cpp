#define NOMINMAX
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>
#include <limits>
#include <cctype>
#include <clocale>
#include <windows.h>

using namespace std;

// Базовый абстрактный класс библиотечного материала
class LibraryItem
{
protected:
    int id;
    string title;
    int year;
    bool available;

public:
    LibraryItem(int id, const string& title, int year)
        : id(id), title(title), year(year), available(true) {
    }

    virtual ~LibraryItem() = default;

    int getId() const { return id; }
    string getTitle() const { return title; }
    bool isAvailable() const { return available; }
    void setAvailable(bool status) { available = status; }

    // Чисто виртуальная функция для вывода информации о предмете
    virtual void display() const = 0;

    // Возвращает тип материала (для отображения в меню)
    virtual string getType() const = 0;
};

// Класс Книга
class Book : public LibraryItem
{
    string author;
    string isbn;
    int pages;

public:
    Book(int id, const string& title, int year, const string& author,
        const string& isbn, int pages)
        : LibraryItem(id, title, year), author(author), isbn(isbn), pages(pages) {
    }

    void display() const override
    {
        cout << "Тип: Книга\n"
            << "ID: " << id << "\n"
            << "Название: " << title << "\n"
            << "Автор: " << author << "\n"
            << "Год: " << year << "\n"
            << "ISBN: " << isbn << "\n"
            << "Страниц: " << pages << "\n"
            << "Доступность: " << (available ? "доступна" : "выдана") << "\n";
    }

    string getType() const override { return "Book"; }
};

// Класс Журнал
class Magazine : public LibraryItem
{
    int issueNumber;
    string publisher;

public:
    Magazine(int id, const string& title, int year, int issueNumber,
        const string& publisher)
        : LibraryItem(id, title, year), issueNumber(issueNumber), publisher(publisher) {
    }

    void display() const override
    {
        cout << "Тип : Журнал\n"
            << "ID: " << id << "\n"
            << "Название: " << title << "\n"
            << "Номер выпуска: " << issueNumber << "\n"
            << "Издательство: " << publisher << "\n"
            << "Год: " << year << "\n"
            << "Доступность: " << (available ? "доступен" : "выдан") << "\n";
    }

    string getType() const override { return "Magazine"; }
};

// Класс DVD
class DVD : public LibraryItem
{
    string director;
    int duration; // в минутах

public:
    DVD(int id, const string& title, int year, const string& director,
        int duration)
        : LibraryItem(id, title, year), director(director), duration(duration) {
    }

    void display() const override
    {
        cout << "Тип : DVD\n"
            << "ID : " << id << "\n"
            << "Название : " << title << "\n"
            << "Режиссёр : " << director << "\n"
            << "Год : " << year << "\n"
            << "Длительность : " << duration << " мин.\n"
            << "Доступность : " << (available ? "доступен" : "выдан") << "\n";
    }

    string getType() const override { return "DVD"; }
};

// Класс управления библиотекой
class LibraryManager
{
private:
    vector<unique_ptr<LibraryItem>> items;
    int nextId = 1;

public:
    // Добавить книгу
    void addBook()
    {
        string title, author, isbn;
        int year, pages;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите название книги : ";
        getline(cin, title);
        cout << "Введите автора : ";
        getline(cin, author);
        cout << "Введите год издания : ";
        cin >> year;
        cin.ignore();
        cout << "Введите ISBN : ";
        getline(cin, isbn);
        cout << "Введите количество страниц : ";
        cin >> pages;

        items.push_back(make_unique<Book>(nextId++, title, year, author, isbn, pages));
        cout << "Книга успешно добавлена с ID " << nextId - 1 << ".\n";
    }
    // Добавить журнал
    void addMagazine()
    {
        string title, publisher;
        int year, issueNumber;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите название журнала : ";
        getline(cin, title);
        cout << "Введите издательство : ";
        getline(cin, publisher);
        cout << "Введите год выпуска : ";
        cin >> year;
        cout << "Введите номер выпуска : ";
        cin >> issueNumber;

        items.push_back(make_unique<Magazine>(nextId++, title, year, issueNumber, publisher));
        cout << "Журнал успешно добавлен с ID " << nextId - 1 << ".\n";
    }

    // Добавить DVD
    void addDVD()
    {
        string title, director;
        int year, duration;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите название DVD : ";
        getline(cin, title);
        cout << "Введите режиссёра : ";
        getline(cin, director);
        cout << "Введите год выпуска : ";
        cin >> year;
        cout << "Введите длительность (в минутах) : ";
        cin >> duration;

        items.push_back(make_unique<DVD>(nextId++, title, year, director, duration));
        cout << "DVD успешно добавлен с ID " << nextId - 1 << ".\n";
    }

    // Удалить материал по ID
    void removeItem()
    {
        int id;
        cout << "Введите ID материала для удаления : ";
        cin >> id;

        auto it = find_if(items.begin(), items.end(),
            [id](const unique_ptr<LibraryItem>& item)
            {
                return item->getId() == id;
            });

        if (it != items.end())
        {
            items.erase(it);
            cout << "Материал с ID " << id << " удалён.\n";
        }
        else
        {
            cout << "Материал с ID " << id << " не найден.\n";
        }
    }

    // Поиск материалов по названию (частичное совпадение без учёта регистра)
    void searchByTitle()
    {
        string query;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите название для поиска : ";
        getline(cin, query);

        // Приводим запрос к нижнему регистру
        string lowerQuery = query;
        transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);

        bool found = false;
        for (const auto& item : items)
        {
            string title = item->getTitle();
            transform(title.begin(), title.end(), title.begin(), ::tolower);
            if (title.find(lowerQuery) != string::npos)
            {
                item->display();
                cout << "------------------------\n";
                found = true;
            }
        }

        if (!found)
        {
            cout << "Ничего не найдено по запросу \"" << query << "\".\n";
        }
    }

    // Показать все материалы
    void displayAll() const
    {
        if (items.empty())
        {
            cout << "Библиотека пуста.\n";
            return;
        }

        cout << "\n=== Список всех материалов ===\n";
        for (const auto& item : items)
        {
            item->display();
            cout << "------------------------\n";
        }
    }

    // Изменить статус доступности (выдать/вернуть)
    void toggleAvailability()
    {
        int id;
        cout << "Введите ID материала для изменения статуса : ";
        cin >> id;

        auto it = find_if(items.begin(), items.end(),
            [id](const unique_ptr<LibraryItem>& item)
            {
                return item->getId() == id;
            });

        if (it != items.end())
        {
            bool current = (*it)->isAvailable();
            (*it)->setAvailable(!current);
            cout << "Статус материала с ID " << id << " изменён на "
                << ((*it)->isAvailable() ? "доступен" : "выдан") << ".\n";
        }
        else
        {
            cout << "Материал с ID " << id << " не найден.\n";
        }
    }
    // Меню выбора типа добавляемого материала
    void addItemMenu()
    {
        int choice;
        cout << "\nВыберите тип материала :\n"
            << "1. Книга\n"
            << "2. Журнал\n"
            << "3. DVD\n"
            << "Ваш выбор : ";
        cin >> choice;

        switch (choice)
        {
        case 1: addBook(); break;
        case 2: addMagazine(); break;
        case 3: addDVD(); break;
        default: cout << "Неверный выбор.\n";
        }
    }
};

// Очистка консоли (платформозависимо)
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#endif
}

// Главное меню
void showMenu()
{
    cout << "\n========= СИСТЕМА УПРАВЛЕНИЯ БИБЛИОТЕКОЙ =========\n"
        << "1. Добавить новый материал\n"
        << "2. Удалить материал по ID\n"
        << "3. Найти материал по названию\n"
        << "4. Показать все материалы\n"
        << "5. Изменить статус доступности (выдать/вернуть)\n"
        << "0. Выход\n"
        << "Ваш выбор : ";
}

int main()
{
    setlocale(LC_ALL, "Russian");

#ifdef  _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif


    LibraryManager library;
    int choice;

    do
    {
        showMenu();
        cin >> choice;

        // Обработка некорректного ввода
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода. Пожалуйста, введите число.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            library.addItemMenu();
            break;
        case 2:
            library.removeItem();
            break;
        case 3:
            library.searchByTitle();
            break;
        case 4:
            library.displayAll();
            break;
        case 5:
            library.toggleAvailability();
            break;
        case 0:
            cout << "Выход из программы.\n";
            break;
        default:
            cout << "Неверный пункт меню. Попробуйте снова.\n";
        }

        // Пауза перед повторным отображением меню (кроме выхода)
        if (choice != 0)
        {
            cout << "\nНажмите Enter, чтобы продолжить...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }

    } while (choice != 0);

    return 0;
}