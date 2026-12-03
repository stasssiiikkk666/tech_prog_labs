#pragma once
#include <iostream>
#include <string>
#include "Student.h"
using namespace std;

class Group {
private:
	string subjects; //предметы
	Student* arrayStudents;
	float averageMark; //средний балл ГРУППЫ
	int groupNumber;
	int sizeGroup = 0;
public:
	Group();
	Group(string subjects, int group);
	Group(const Group& other);
	~Group();

	void SetSubjects(string subjects) { this->subjects = subjects; }
	void SetArrayStudents(string FIO, string grades);
	void SetAverageMark();

	string GetSubjects() const { return subjects; }
	int GetGroupNumber()const {return groupNumber;}
	float GetAverageMark() const { return averageMark; }
	Student* GetArrayStudents() const { return arrayStudents; }
	int GetSizeGroup() const { return sizeGroup; }

	void AddStudent();
	void PrintStudents() const;
	void DeleteStudents();
	void DeleteGroup();

	string& ValidFIO(string& FIO);
	string& ValidGrades(string& marks);
	Group& operator=(const Group& other);
};