#include "Keeper.h"

Keeper::Keeper()
{
	arrayGroups = nullptr;
	cout << "Keeper Default Constructor was called." << endl;
}

Keeper::Keeper(const Keeper& other)
{
	this->arrayGroups = nullptr;
	this->sizeKeeper = other.sizeKeeper;
	if (other.sizeKeeper != 0 && other.arrayGroups != nullptr) {
		Group* copyArray = new Group[other.sizeKeeper];
		for (int i = 0; i < other.sizeKeeper; i++) {
			copyArray[i] = other.arrayGroups[i];
		}
		arrayGroups = copyArray;
	}
}

Keeper::~Keeper()
{
	if (sizeKeeper > 0) {
		delete[] arrayGroups;
		arrayGroups = nullptr;
	}
	cout << "Keeper Destructor was called." << endl;
}

void Keeper::SetArrayGroup(string subjects, int groupNumber)
{
	if (sizeKeeper == 0 && arrayGroups == nullptr) {
		arrayGroups = new Group[sizeKeeper + 1];
		arrayGroups[sizeKeeper] = Group(subjects, groupNumber);
	}
	else {
		Group* copyArray = new Group[sizeKeeper + 1];
		for (int i = 0; i < sizeKeeper; i++) {
			copyArray[i] = arrayGroups[i];
		}
		copyArray[sizeKeeper] = Group(subjects, groupNumber);
		delete[] arrayGroups;
		arrayGroups = copyArray;
	}
	sizeKeeper++;
	cout << "Group " << groupNumber << " has successfully added." << endl;
}

void Keeper::FindGroup(int number, int choice)
{
	bool isExisted = false;
	int index = 0;
	for (int i = 0; i < sizeKeeper; i++) {
		if (arrayGroups[i].GetGroupNumber() == number) {
			isExisted = true;
			index = i;
			break;
		}
		else { continue; }
	}
	if (isExisted == false) { cout << "Group with number " << number << " doesn't existed" << endl; }
	else if (isExisted && choice == 1) { arrayGroups[index].AddStudent(); }
	else if (isExisted && choice == 3) { arrayGroups[index].PrintStudents(); }
}

void Keeper::PrintGroups() const
{
	if (sizeKeeper > 0) {
		for (int i = 0; i < sizeKeeper; i++) {
			cout << endl;
			cout << "Group number: " << arrayGroups[i].GetGroupNumber() << endl;
			cout << "Group's subjects: " << arrayGroups[i].GetSubjects() << endl;
			cout << "Amount of students: " << arrayGroups[i].GetSizeGroup() << endl;
		}
	}
	else {
		cout << "Before Printing, please, add 1 or more group(s)!" << endl;
	}
}

Keeper& Keeper::operator=(const Keeper& other)
{
	if (this != &other) {
		this->sizeKeeper = other.sizeKeeper;
		if (other.sizeKeeper != 0 && other.arrayGroups != nullptr) {
			Group* copyArray = new Group[other.sizeKeeper];
			for (int i = 0; i < other.sizeKeeper; i++) {
				copyArray[i] = other.arrayGroups[i];
			}
			delete[] this->arrayGroups;
			this->arrayGroups = copyArray;
		}
		else if (other.sizeKeeper == 0 && other.arrayGroups == nullptr) {
			delete[] this->arrayGroups;
			this->arrayGroups = nullptr;
		}
	}
	return *this;
}
