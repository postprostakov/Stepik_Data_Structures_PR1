#include "Data.h"

struct Profile* pstudents(char* Filename);
Node* createList(int length);
int countStudents(char* Filename, int& Count);
void sortList(Node* curr, int& Count);
bool  addStudent(char* fileNameá, struct Profile* students);
void readStudent(char* Filename, struct Profile* pstudents);
void writeStudents(char* Filename, struct Profile* pstudents, int& Count);
void readStudents(char* Filename, struct Profile* pstudents, int& Count);
void groupStudent(char* fileName, struct Profile* pstudents);
void topStudent(char* fileName, struct Profile* pstudents);
void maleFemale(char* fileName, struct Profile* pstudents);
void changeStudent(char* fileName, struct Profile* pstudents);
void changeStudent(char* fileName, struct Profile* pstudents);
