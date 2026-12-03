#include "Group.h"
#include "Student.h"
#include <regex>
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

Group::Group(const Group& other)
{
	this->groupNumber = other.groupNumber;
	this->averageMark = 0.0f;
	this->subjects = other.subjects;
	this->sizeGroup = other.sizeGroup;
	this->averageMark = other.averageMark;
	this->arrayStudents = nullptr;

	if (other.arrayStudents != nullptr) {
		Student* copyArray = new Student[other.sizeGroup];
		for (int i = 0; i < other.sizeGroup; i++) {
			copyArray[i] = other.arrayStudents[i];
		}
		this->arrayStudents = copyArray;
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
	this->SetAverageMark();
	cout << "Student was successfully added!" << endl;
}

void Group::SetAverageMark()
{
	if (sizeGroup == 0) {
		throw Exceptions{ "Dividing by zero isn't apply!!!" };
	}
	else {
		float sum = 0.0;
		for (int i = 0; i < sizeGroup; i++) {
			sum += this->arrayStudents[i].GetAverageMark();
		}
		averageMark = sum / sizeGroup;
	}
}

void Group::AddStudent()
{
	string FIO = "", marks = "";
	bool validData = false;
	try {
		FIO = ValidFIO(FIO);
		marks = ValidGrades(marks);
		validData = true;
	}
	catch (const Exceptions& ex) {
		cout << "Fail adding student " << FIO << endl;
		cout << ex.GetMessge() << endl;
	}
	if (validData == true) { SetArrayStudents(FIO, marks); }
}

void Group::PrintStudents() const
{
	if (sizeGroup > 0) {
		for (int i = 0; i < sizeGroup; i++) {
			cout << "\nStudent's full name: " << arrayStudents[i].GetFIO() << endl;
			cout << "Student's group: " << this->GetGroupNumber() << endl;
			cout << "Student's grades: ";
			cout << "[" << arrayStudents[i].GetGradesArray() << "]" << endl;
			cout << "Average grade: " << arrayStudents[i].GetAverageMark() << endl;
		}
	}
	else {
		cout << "Before Printing, please, add 1 or more student(s)!" << endl;
	}
}

void Group::DeleteStudents()
{
	string FIO = "";
	FIO= ValidFIO(FIO);
	for (size_t i = 0; i < GetSizeGroup(); i++) {
		if (arrayStudents[i].GetFIO() == FIO) {
			arrayStudents[i].DeleteStudent();
			sizeGroup--;
			this->SetAverageMark();
			cout << "Student with FIO: " << FIO << " was deleted from the Group "
				<< this->GetGroupNumber() << " successfully!";
			break;
		}
		else if (i == GetSizeGroup()) { cout << "Student with FIO: " << FIO << " doesn't exist!"; }
		else { continue; }
	}
}

void Group::DeleteGroup()
{
	this->~Group();
}

string& Group::ValidFIO(string& FIO)
{
	bool isValid = false;
	const regex r(R"(^\s*[A-Z][-a-z]{1,100}\s(?:[A-Z]\.){1,3}$)");
	
	do {
		cout << "Enter full name of student (Ivanov I.I.): ";
		getline(cin, FIO);
		if (regex_match(FIO, r)) {
			isValid = true;
		}
	} while (isValid == false);
	return FIO;
}

string& Group::ValidGrades(string& marks)
{
	bool isValid = false;
	const regex invalid(R"((?:\s+))");
	do {
		cout << "Enter student's grades: ";
		getline(cin, marks);
		if (regex_match(marks, invalid) || marks.empty()) {
			isValid = false;
		}
		else { isValid = true; }
	} while (isValid == false);

	size_t posInvalid = 0, posValid = 0, i = 0;
	while (i < marks.length() + 1) {
		posInvalid = marks.find_first_not_of("345 ", posInvalid);
		posValid = marks.find_first_of("345", posInvalid);

		if (posInvalid == std::string::npos && posValid == std::string::npos) { break; }
		if (posInvalid != std::string::npos) { i = posInvalid; }

		cout << "\nMark " << marks[posInvalid] << " isn't invalid!!! It will be deleted from array." << endl;
		if (i == 0) {
			marks.erase(posInvalid, posValid - posInvalid);
		}
		else if (i == marks.length() - 1) {
			marks.erase(posInvalid);
		}
		else {
			marks.replace(posInvalid, posValid - posInvalid, " ");
			posValid = marks.find_first_of("345", posInvalid);

			posInvalid = posValid;
			i = posValid;
		}
		if (marks.empty()) {
			throw Exceptions{ "None of the grades are valid!" };
		}
	}
	string validMarks = "345";
	for (size_t j = 0; j < marks.length() - 1; j) {
		if (marks[j] == ' ' && marks[j + 1] == ' ') {
			marks.erase(j, 1);
		}
		else if (validMarks.find(marks[j]) != string::npos && validMarks.find(marks[j + 1]) != string::npos) {
			marks.insert(j + 1, " ");
			j++;
		}
		else { j++; }
	}
	if (marks[marks.length() - 1] == ' ') {
		marks.erase(marks.length() - 1, 1);
		}
	return marks;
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


