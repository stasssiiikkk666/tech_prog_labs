#pragma once
#include <iostream>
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
	Group* GetArray() {	return arrayGroups;	}

	void FindGroup(int number, int choice);
	void PrintGroups() const;
	void PrintStudents() const;

	Keeper& operator=(const Keeper& other);
};
