#include <iostream>
#include <ostream>
#include <cstring>
#include <vector>
#include <cstdlib>
#include<locale.h>
#include < Windows.h >
#include <fstream>
#include <string>
using namespace std;


struct Profile {
    int numStudent; //Номер студента
    string fullName; // Фамилия Имя Отчество
    string sex;         // Пол: M/W
    int group;        // Номер группы
    int id;           // Номер студента в  списке 
    int grades[8];    // Оценки за экзамены и диф. зачёты
    string depart;   // Форма обучения
    int averageGrade; //Средняя оценка  


};

struct Node
{
    string name;
    int avGrade;
    Node* tail;

};