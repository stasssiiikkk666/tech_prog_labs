#include "Group.h"
#include "Student.h"
using namespace std;

Group::Group()
{
	this->arrayStudents = nullptr;
	this->averageMark = 0.0f;
	this->groupNumber = 0;
	this->subjects = "";
	cout << "Group Default Constructor was called." << endl;
}

Group::Group(string subjects, int group)
{
	this->arrayStudents = nullptr;
	this->averageMark = 0.0f;
	this->groupNumber = group;
	this->subjects = subjects;
	cout << "Group Constructor with Parameters was called." << endl;
}

Group::Group(Group& other)
{
	this->groupNumber = other.groupNumber;
	this->averageMark = 0.0f;
	this->subjects = other.subjects;
	this->sizeGroup = other.sizeGroup;
	this->arrayStudents = nullptr;

	if (other.arrayStudents != nullptr) {
		Student* copyArray = new Student[other.sizeGroup];
		for (int i = 0; i < other.sizeGroup; i++) {
			copyArray[i] = other.arrayStudents[i];
		}
		this->arrayStudents = copyArray;
		this->averageMark = other.averageMark;
	}
}

Group::~Group()
{
	if (sizeGroup > 0) {
		delete[] arrayStudents;
		arrayStudents = nullptr;
	}
	cout << "Group Destructor was called." << endl;
}

void Group::SetArrayStudents(string FIO, string grades)
{
	if (sizeGroup == 0 && arrayStudents == nullptr) {
		arrayStudents = new Student[sizeGroup + 1];
		arrayStudents[sizeGroup] = Student(FIO, grades);
	}
	else {
		Student* copyArray = new Student[sizeGroup + 1];
		for (int i = 0; i < sizeGroup; i++) {
			copyArray[i] = arrayStudents[i];
		}
		copyArray[sizeGroup] = Student(FIO, grades);
		delete[] arrayStudents;
		arrayStudents = copyArray;
	}
	sizeGroup++;
	cout << "Student was successfully added!" << endl;
}

void Group::SetAverageMark()
{
	float sum = 0.0;
	for (int i = 0; i < sizeGroup; i++) {
		sum += this->arrayStudents[i].GetAverageMark();
	}
	averageMark = sum / sizeGroup;
}

void Group::AddStudent()
{
	string FIO, grades;
	cout << "Enter full name of student: ";
	getline(cin, FIO);
	cout << "Enter student's grades: ";
	getline(cin, grades);
	SetArrayStudents(FIO, grades);
}

void Group::PrintStudents() const
{
	if (sizeGroup > 0) {
		for (int i = 0; i < sizeGroup; i++) {
			cout << "Student's full name: " << arrayStudents[i].GetFIO() << endl;
			cout << "[" << arrayStudents[i].GetGradesArray() << "]" << endl;
			cout << "Average grade: " << arrayStudents[i].GetAverageMark() << endl;
		}
	}
	else {
		cout << "Before Printing, please, add 1 or more student(s)!" << endl;
	}
}

Group& Group::operator=(const Group& other)
{
	if (this != &other) {
		this->groupNumber = other.groupNumber;
		this->averageMark = other.averageMark;
		this->subjects = other.subjects;
		this->sizeGroup = other.sizeGroup;
		if (other.sizeGroup != 0 && other.arrayStudents != nullptr) {
			Student* copyArray = new Student[other.sizeGroup];
			for (int i = 0; i < other.sizeGroup; i++) {
				copyArray[i] = other.arrayStudents[i];
			}
			delete[] this->arrayStudents;
			this->arrayStudents = copyArray;
		}
		else if (other.sizeGroup == 0 && other.arrayStudents == nullptr) {
			delete[] this->arrayStudents;
			this->arrayStudents = nullptr;
		}
	}
	return *this;
}


