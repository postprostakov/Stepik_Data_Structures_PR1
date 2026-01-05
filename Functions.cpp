#include "Functions.h"

struct Profile* pstudents(char* Filename)
{
    int Count = 0;
    ifstream database;   // Создали поток ввода для чтения данных из файла
    database.open(Filename);  // Открыли файл
    if (!database.is_open())  //  Проверили удалось ли открыть файл
        cout << "Открыть файл не удалось!\n";
    else
    {
        int size;
        size = countStudents(Filename, Count);
        if (size < 1)
            cout << "Студентов в базе нет" << endl;
        else
        {
            Profile pstudents[3];

            for (int i = 0; i < size; i++) // Считываем данные всех студентов в массив структур
            {
                database >> pstudents[i].numStudent;
                database >> pstudents[i].fullName;
                database >> pstudents[i].sex;
                database >> pstudents[i].group;
                database >> pstudents[i].id;
                for (int j = 0; j < 3; j++)
                {
                    database >> pstudents[i].grades[j];
                }
                database >> pstudents[i].depart;
            }
            database.close(); // Закрываем файл
            return pstudents;

        }
    }
}

Node* createList(int length)
{
    Node* curr = 0,     // Адрес очередного элемента списка
        * next = 0;     // Адрес следующего за очередным элемента списка
    // Начинаем создавать список с последнего элемента
    for (int i = 1; i <= length; ++i) {
        // Создаем очередной элемент списка
        curr = new Node;
        // В адресную часть записываем адрес следующего
        // за очередным элемента списка
        curr->tail = next;
        // Запоминаем адрес очередного элемента в качестве
        // следующего элемента для следующего шага цикла
        next = curr;
    }
    // Возвращаем адрес последнего созданного элемента, 
    // как адрес первого элемента списка
    return curr;
}

void sortList(Node *curr, int &Count)
 {
     Node* temp = 0;
     temp = new Node;
     Node* next = 0;
   
     next=curr->tail;
     
     
         while(next)
         {

             if (next->avGrade<curr->avGrade)
             {
                 temp = next;
                 temp->name = next->name;
                 temp->avGrade = next->avGrade;
                 temp->tail = next->tail;
                 next = curr;
                 next->name = curr->name;
                 next->avGrade = curr->avGrade;
                 next->tail = curr->tail;
                 curr = temp;
                 curr->name = temp->name;
                 curr->avGrade = temp->avGrade;
                 curr->tail = temp->tail;
                 next = curr->tail;
              }
             else {
                 curr = curr->tail;
                 next = curr->tail;

             }
           
         }
     
 }

int countStudents(char* Filename, int& Count)
{
    ifstream database;   // Создали поток ввода для чтения данных из файла
    database.open(Filename);  // Открыли файл
    if (!database.is_open())  //  Проверили удалось ли открыть файл
    {
        cout << "Открыть файл не удалось!\n";
        return 0;   // Файл не открыт 
    }

    else
    {
        int temp = 0;
        string data;
        while (!database.eof())
        {
            getline(database, data);
            temp++;
        }
        database.close();
        Count = temp / 14;
        return Count;
    }


}

bool  addStudent(char* fileNameб, struct Profile* students) {
    Profile student;
    int Count = 0;
    readStudents(fileNameб, students, Count);
    ofstream File;   // Создали поток вывода для записи данных в файл
    File.open(fileNameб, ofstream::app);  // Открыли файл
    if (!File.is_open())  //  Проверили удалось ли открыть файл
    {
        cout << "Открыть файл не удалось! \n";
        return 0;   // Файл не открыт
    }
    cin.clear();
    int stop = 1;

    while (stop)
    {
        int Num;
        int temp = 0;
        cout << "Введите номер студента" << endl;
        cin >> Num;

        for (size_t i = 0; i < Count; i++)
        {
            if (students[i].numStudent == Num)
                temp++;
        }

        if (temp != 0)
        {
            cout << "Студент с таким номером уже внесен в базу данных" << endl;
            cout << "Если хотите добавить еще одного студента, введите 1. Если нет, введите 0" << endl;
            cin >> stop;
            if (stop != 1)
                stop = 0;
            File.close();  // Закрываем файл
        }

        else
        {
            student.numStudent = Num;
            File << student.numStudent << endl;

            cout << "Введите ФИО" << endl;
            cin >> student.fullName;
            File << student.fullName << endl;

            cout << "Введите Пол" << endl;// Через оператор "." инициализируем номер в списке группы
            cin >> student.sex;
            File << student.sex << endl;

            cout << "Введите Номер группы" << endl;// Через оператор "." инициализируем ФИО
            cin >> student.group;
            File << student.group << endl;

            cout << "Введите Номер в списке группы" << endl;// Через оператор "." инициализируем номер группы
            cin >> student.id;
            File << student.id << endl;

            for (int i = 1; i < 4; i++)
            {
                cout << "Введите оценку за " << i << "-й экзамен" << endl;
                cin >> student.grades[i - 1];
                File << student.grades[i - 1] << endl;
            }

            for (int i = 1; i < 6; i++)
            {
                cout << "Введите оценку за " << i << "-й зачет" << endl;
                cin >> student.grades[i - 1];
                File << student.grades[i - 1] << endl;
            }

            cout << "Введите Форму обучения" << endl;// Через оператор "." инициализируем пол
            cin >> student.depart;    // Через оператор "." инициализируем форму обучения
            File << student.depart << endl;
           


            cout << "Если хотите добавить еще одного студента, введите 1. Если нет, введите 0" << endl;
            cin >> stop;
            if (stop != 1)
                stop = 0;
            File.close();  // Закрываем файл

        }
    }

}

void readStudent(char* Filename, struct Profile* pstudents)
{
    int Count = 0;
    ifstream database;   // Создали поток ввода для чтения данных из файла
    database.open(Filename);  // Открыли файл
    if (!database.is_open())  //  Проверили удалось ли открыть файл
        cout << "Открыть файл не удалось!\n";
    else
    {
        int size;
        size = countStudents(Filename, Count);
        if (size < 1)
            cout << "Студентов в базе нет" << endl;
        else
        {

            for (int i = 0; i < size; i++) // Считываем данные всех студентов в массив структур
            {
                database >> pstudents[i].numStudent;
                database >> pstudents[i].fullName;
                database >> pstudents[i].sex;
                database >> pstudents[i].group;
                database >> pstudents[i].id;
                for (int j = 0; j < 8; j++)
                {
                    database >> pstudents[i].grades[j];
                }
                database >> pstudents[i].depart;
            }
            database.close(); // Закрываем файл
        }
    }

    bool stop = 1;
    int choice;
    int Num;
    cout << "Введите номер студента" << endl;
    cin >> Num;

    while (stop)
    {

        cout << "1.Вывести ФИО студента " << endl;
        cout << "2.Вывести пол студента" << endl;
        cout << "3.Вывести номер группы студента" << endl;
        cout << "4.Вывести номер студента в группе" << endl;
        cout << "5.Вывести оценки студента за экзамены и дифференцированные зачеты" << endl;
        cout << "6.Вывести форму обучения студента" << endl;
        cout << "7.Выход из меню" << endl;
        cout << "Выберите пункт меню. И введите номер выбранного пункта = ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            cout << "\n";
            cout << pstudents[Num - 1].fullName << endl;
            cout << "\n";
            break;
        }

        case 2:
        {
            cout << "\n";
            cout << pstudents[Num - 1].sex << endl;
            cout << "\n";

            break;
        }

        case 3:
        {
            cout << "\n";
            cout << pstudents[Num - 1].group << endl;
            cout << "\n";

            break;
        }
        case 4:
        {
            cout << "\n";
            cout << pstudents[Num - 1].id << endl;
            cout << "\n";
            break;
        }
        case 5:
        {
            cout << "\n";
            for (int i = 1; i < 4; i++)
            {
                cout << "Оценка за " << i << "-й экзамен:" << endl;
                cout << pstudents[Num - 1].grades[i - 1] << endl;
            }
            for (int i = 4; i < 9; i++)
            {
                cout << "Оценка за " << i - 3 << "-й зачет:" << endl;
                cout << pstudents[Num - 1].grades[i - 1] << endl;
            }

            cout << "\n";
            break;
        }
        case 6:
        {
            cout << "\n";
            cout << pstudents[Num - 1].depart << endl;
            cout << "\n";
            break;
        }

        default:
            stop = 0;
            cout << "\n";
            break;
        }

    }
}

void writeStudents(char* Filename, struct Profile* pstudents, int& Count)
{
    ofstream database;   // Создали поток ввода для записи данных из файла
    database.open(Filename);  // Открыли файл
    if (!database.is_open())  //  Проверили удалось ли открыть файл
        cout << "Открыть файл не удалось!\n";
    else
    {
        int size;
        size = Count;
        if (size < 1)
            cout << "Студентов в базе нет" << endl;
        else
        {

            for (int i = 0; i < size; i++) // Записываем данные всех студентов в файл
            {
                database << pstudents[i].numStudent << endl;
                database << pstudents[i].fullName << endl;
                database << pstudents[i].sex << endl;
                database << pstudents[i].group << endl;
                database << pstudents[i].id << endl;
                for (int j = 0; j < 8; j++)
                {
                    database << pstudents[i].grades[j] << endl;;
                }
                database << pstudents[i].depart << endl;
            }
            database.close(); // Закрываем файл
        }
    }

}

void readStudents(char* Filename, struct Profile* pstudents, int& Count)
{
    ifstream database;   // Создали поток ввода для чтения данных из файла
    database.open(Filename);  // Открыли файл
    if (!database.is_open())  //  Проверили удалось ли открыть файл
        cout << "Открыть файл не удалось!\n";
    else
    {
        int size;
        size = countStudents(Filename, Count);
        if (size < 1)
            cout << "Студентов в базе нет" << endl;
        else
        {

            for (int i = 0; i < size; i++) // Считываем данные всех студентов в массив структур
            {
                database >> pstudents[i].numStudent;
                database >> pstudents[i].fullName;
                database >> pstudents[i].sex;
                database >> pstudents[i].group;
                database >> pstudents[i].id;
                for (int j = 0; j < 8; j++)
                {
                    database >> pstudents[i].grades[j];
                }
                database >> pstudents[i].depart;
            }
            database.close(); // Закрываем файл
        }
    }

}

void groupStudent(char* fileName, struct Profile* pstudents)
{
    int groupNumber;
    int Count = 0;
    readStudents(fileName, pstudents, Count);
    cout << "Введите номер интересующей вас группы" << endl;
    cin >> groupNumber;

    for (size_t i = 0; i < 4; i++)
    {
        if (pstudents->group == groupNumber)
        {
            cout << "\n";
            cout << "Номер студента: " << endl;
            cout << pstudents->numStudent << endl;
            cout << "ФИО студента: " << endl;
            cout << pstudents->fullName << endl;
            cout << "Пол студента: " << endl;
            cout << pstudents->sex << endl;
            cout << "Номер группы студента: " << endl;
            cout << pstudents->group << endl;
            cout << "Номер студента в группе:" << endl;
            cout << pstudents->id << endl;
            for (int i = 1; i < 4; i++)
            {
                cout << "Оценка за " << i << "-й экзамен:" << endl;
                cout << pstudents->grades[i - 1] << endl;
            }
            for (int i = 4; i < 9; i++)
            {
                cout << "Оценка за " << i - 3 << "-й зачет:" << endl;
                cout << pstudents->grades[i - 1] << endl;
            }
            cout << "Форма обучения студента: " << endl;
            cout << pstudents->depart << endl;

            cout << "\n";

        }
        pstudents = pstudents + 1;
    }

}

void topStudent(char* fileName, struct Profile* pstudents)
{
    int Count = 0;
    readStudents(fileName, pstudents, Count);
    countStudents(fileName, Count);
    int sumGrade = 0;
    int averageGrade;


    Node* list = createList(Count);
    Node* curr = list;



    for (size_t i = 0; i < Count; i++)
    {

        for (size_t k = 0; k < 8; k++)
        {
            sumGrade += pstudents->grades[k];
        }
        averageGrade = sumGrade / 8;
        pstudents->averageGrade = averageGrade;
        curr->name = pstudents->fullName;
        curr->avGrade = pstudents->averageGrade;
        curr = curr->tail;
        averageGrade = 0;
        sumGrade = 0;
        pstudents++;

    }

    sortList(list, Count);

    curr = list;
    while (curr)
    {
        cout << "Средняя оценка " << curr->name << ":" << endl;
        cout << curr->avGrade << endl;
        curr = curr->tail;
    }
    cout << "\n";
}

void maleFemale(char* fileName, struct Profile* pstudents)
{
    int Count = 0;
    readStudents(fileName, pstudents, Count);
    countStudents(fileName, Count);
    int tempFem = 0, tempMale = 0;


    for (size_t i = 0; i < Count; i++)
    {
        if (pstudents->sex == "Ж")
            tempFem++;
        else
        {
            tempMale++;
        }
        pstudents++;
    }

    cout << "Количество женщин: " << tempFem << endl;
    cout << "Количество мужчин: " << tempMale << endl;
    cout << "\n";

}

void changeStudent(char* fileName, struct Profile* pstudents)
{
    int groupNumber;
    int Count = 0;
    readStudents(fileName, pstudents, Count);

    bool stop = 1;
    int choice;
    int Num;
    cout << "Введите номер студента, данные которого вы хотите изменить" << endl;
    cin >> Num;

    while (stop)
    {

        cout << "1.Изменить ФИО студента " << endl;
        cout << "2.Изменить пол студента" << endl;
        cout << "3.Изменить номер группы студента" << endl;
        cout << "4.Изменить номер студента в группе" << endl;
        cout << "5.Изменить оценки студента за экзамены и дифференцированные зачеты" << endl;
        cout << "6.Изменить форму обучения студента" << endl;
        cout << "7.Записать измененные данные в файл" << endl;
        cout << "Выберите пункт меню. И введите номер выбранного пункта = ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            cout << "\n";
            cout << "Введите новую ФИО студента" << endl;
            cin >> pstudents[Num - 1].fullName;
            cout << "\n";
            break;
        }

        case 2:
        {
            cout << "\n";
            cout << pstudents[Num - 1].sex << endl;
            cout << "\n";

            break;
        }

        case 3:
        {
            cout << "\n";
            cout << pstudents[Num - 1].group << endl;
            cout << "\n";

            break;
        }
        case 4:
        {
            cout << "\n";
            cout << pstudents[Num - 1].id << endl;
            cout << "\n";
            break;
        }
        case 5:
        {
            cout << "\n";
            for (int i = 1; i < 4; i++)
            {
                cout << "Оценка за " << i << "-й экзамен:" << endl;
                cout << pstudents[Num - 1].grades[i - 1] << endl;
            }
            for (int i = 4; i < 9; i++)
            {
                cout << "Оценка за " << i - 3 << "-й зачет:" << endl;
                cout << pstudents[Num - 1].grades[i - 1] << endl;
            }

            cout << "\n";
            break;
        }
        case 6:
        {
            cout << "\n";
            cout << pstudents[Num - 1].depart << endl;
            cout << "\n";
            break;
        }

        default:
            stop = 0;
            cout << "\n";
            break;
        }


    }

    writeStudents(fileName, pstudents, Count);

}
