#include <iostream>
#include "Keeper.h"
#include "Exceptions.h"
#include <string>
#include <sstream>


using namespace std;

Keeper keeper;
void Zadanie1Menu();
void EditGroup();
void Zadanie2Menu();
void ClearScreen() { system("cls"); }

int main()
{
	//setlocale(LC_ALL, "Russian");

	string choice;
	do {
		ClearScreen();
		cout << "--- Menu ---" << endl;
		cout << "[1] Task 1 " << endl;
		cout << "[2] Task 2 " << endl;
		cout << "[0] Exit" << endl;
		cout << "Enter your choice: ";
		getline(cin, choice);
		switch (stoi(choice)) {
		case 1: 
			Zadanie1Menu();
			break;
		case 2: 
			Zadanie2Menu();
			break;
		default:
			cout << "Choose number from 0 to 2 (0 - exit)!!!" << endl;
			break;
		}
	} while (stoi(choice) != 0);
}

void Zadanie1Menu()
{
	string choice;
	do {
		ClearScreen();
		cout << "--- Menu Task 1 ---" << endl;
		cout << "[1] Add Group" << endl;
		cout << "[2] Print Groups" << endl;
		cout << "[3] Edit Group" << endl;
		cout << "[0] Back" << endl;
		cout << "Enter your choice: ";
		getline(cin, choice);
		switch (stoi(choice)) {
		case 1: {
			string subjects, number;
			cout << "Enter number of the group: ";
			getline(cin, number);
			cout << endl;
			cout << "Enter Group's subject(s): ";
			getline(cin, subjects);
			cout << endl;
			keeper.SetArrayGroup(subjects, stoi(number));
			cin.ignore();
			break;
		}
		case 2:
			keeper.PrintGroups();
			cin.ignore();
			break;
		case 3:
			EditGroup();
			break;
		}
	} while (stoi(choice) != 0);
}

void EditGroup()
{
	string choice;
	do {
		ClearScreen();
		cout << "--- Group Menu ---" << endl;
		cout << "[1] Add Student" << endl;
		cout << "[2] Delete Student" << endl;
		cout << "[3] Print Students" << endl;
		cout << "[0] Back" << endl;
		cout << "Enter your choice: ";
		getline(cin, choice);
		switch (stoi(choice)) {
		case 1: {
			string number;
			cout << "Enter number of the group: ";
			getline(cin, number);
			keeper.FindGroup(stoi(number), stoi(choice));
			cin.ignore();
			break;
		}
		case 2:
			break;
		case 3:
			try {
				string number;
				cout << "Enter number of the group: ";
				getline(cin, number);
				keeper.FindGroup(stoi(number), stoi(choice));
				cin.ignore();
			}
			catch (const std::exception& ex) {
				cout << ex.what() << endl;
			}
			break;
		}
	} while (stoi(choice) != 0);
}

void Zadanie2Menu()
{
}
