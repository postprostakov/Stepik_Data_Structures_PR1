#include "Functions.h"


int main()
{
    setlocale(LC_ALL, "Rus");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char Filename[] = "baza.txt";

    bool stop = 1;
    int choice;
    int Count;

    struct Profile students[4];

    while (stop)
    {

        cout << "1.Внести в базу данных нового студента " << endl;
        cout << "2.Получить сведения из базы данных" << endl;
        cout << "3.Получить сведения обо всех студентах группы N" << endl;
        cout << "4.Вывести топ самых успешных студентов" << endl;
        cout << "5.Вывести количество женщин и мужчин" << endl;
        cout << "6.Внести изменение в уже имеющуюся запись" << endl;
        cout << "7.Выход из программы." << endl;
        cout << "Выберите пункт меню. И введите номер выбранного пункта = ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            cout << "\n";
            addStudent(Filename, students);
             break;
        }

        case 2:
        {
            cout << "\n";
            readStudent(Filename, students);
            break;
        }
        case 3:
        {
            cout << "\n";
            groupStudent(Filename, students);
            break;
        }
        case 4:
        {
            cout << "\n";
            topStudent(Filename, students);
            break;
        }
        case 5:
        {
            cout << "\n";
           maleFemale(Filename, students);
            break;
        }
        case 6:
        {
            cout << "\n";
            changeStudent(Filename, students);

            break;
        }

        default:
            stop = 0;
            cout << "\n";
            break;
        }

    }

    return 0;
}