#include "Student.h"

Student::Student()
{
	this->FIO = "";
	this->grades = "";
	this->gradesArray = nullptr;
	this->averageMark = 0.0f;
	cout << "Student Default Constructor was called." << endl;
}

Student::Student(string FIO, string grades)
{
	this->FIO = FIO;
	this->gradesArray = nullptr;
	this->averageMark = 0.0f;
	this->grades = grades;
	SetGradesArray(grades);
	SetAverageMark();
	cout << "Student Constructor with Parameters was called." << endl;
	
}

Student::Student(const Student& other)
{
	this->FIO = other.FIO;
	this->grades = other.grades;
	this->averageMark = other.averageMark;
	this->sizeGrades = other.sizeGrades;
	this->gradesArray = nullptr;

	if (other.gradesArray != nullptr) {
		int* copyGrades = new int[other.sizeGrades];
		for (int i = 0; i < other.sizeGrades; i++) {
			copyGrades[i] = other.gradesArray[i];
		}
		this->gradesArray = copyGrades;
	}
}

Student::~Student()
{
	if (sizeGrades > 0) {
		delete[] gradesArray;
		gradesArray = nullptr;
	}
	cout << "Student Destructor was called." << endl;
}

void Student::SetFIO(string FIO)
{
	this->FIO = FIO;
}

void Student::SetGradesArray(string marks)
{
	int mark;
	istringstream iss(marks); //чтение ИЗ входного потока
	while (iss >> mark) {
		if (sizeGrades == 0) {
			gradesArray = new int[sizeGrades + 1];
			gradesArray[sizeGrades] = mark;
		}
		else {
			int* copyArray = new int[sizeGrades + 1];
			for (int i = 0; i < sizeGrades; i++) {
				copyArray[i] = gradesArray[i];
			}
			copyArray[sizeGrades] = mark;
			delete[] gradesArray;
			gradesArray = copyArray;
		}
		sizeGrades++;
	}
}

void Student::SetAverageMark()
{
	float sum = 0;
	for (int i = 0; i < sizeGrades; i++) {
		sum += gradesArray[i];
	}
	averageMark = sum / sizeGrades;
}

//void Student::GetGradesArray() const
//{
//	for (int i = 0; i < sizeGrades; i++) {
//		if (i != sizeGrades - 1) {
//			cout << "[ " << gradesArray
//		}
//	}
//}

Student& Student::operator=(const Student& other)
{
	if (this != &other) {
		this->FIO = other.FIO;
		this->grades = other.grades;
		this->averageMark = other.averageMark;
		this->sizeGrades = other.sizeGrades;
		if (other.sizeGrades > 0 && other.gradesArray != nullptr) {
			int* copyArray = new int[other.sizeGrades];
			for (int i = 0; i < other.sizeGrades; i++) {
				copyArray[i] = other.gradesArray[i];
			}
			delete[] this->gradesArray;
			this->gradesArray = copyArray;
		}
		else if (other.gradesArray == nullptr && other.sizeGrades == 0) {
			delete[] this->gradesArray;
			this->gradesArray = nullptr;
		}
	}
	return *this;
}


