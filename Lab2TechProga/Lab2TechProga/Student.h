#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include "Exceptions.h"
using namespace std;

class Student {
private:
	string FIO;
	string grades;
	int* gradesArray;
	int sizeGrades = 0; //размер массива оценок
	float averageMark; //средий балл конкретного студента
public:
	Student();
	Student(string FIO, string grades);
	Student(const Student& other);
	~Student();

	void SetFIO(string FIO);
	void SetGradesArray(string marks);
	void SetAverageMark();

	string GetFIO() const { return FIO; }
	string GetGradesArray() const { return grades; }
	float GetAverageMark() const { return averageMark; }
	
	void PrintStudent() const;
	void DeleteStudent();
	Student& operator=(const Student& other);
};
ostream& operator<<(ostream& to, const Student& student);
istream& operator>>(istream& from, Student& student);