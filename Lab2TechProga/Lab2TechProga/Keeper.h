#pragma once
#include <iostream>
#include "Exceptions.h"
#include "Group.h"
using namespace std;

class Keeper {
private: 
	Group* arrayGroups;
	int sizeKeeper = 0;
public:
	Keeper();
	Keeper(const Keeper& other);
	~Keeper();

	void SetArrayGroup(string subjects, int groupNumber);
	Group* GetArray() const {	return arrayGroups;	}
	int GetSizeKeeper() const { return sizeKeeper; } 

	void FindGroup(int number, int choice);
	void PrintGroups() const;
	void PrintStudents() const;
	void DeleteGroup(int number);

	Keeper& operator=(const Keeper& other);
};
