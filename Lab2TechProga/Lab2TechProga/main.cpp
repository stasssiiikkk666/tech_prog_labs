#include <iostream>
#include "Keeper.h"
#include "Exceptions.h"
#include "Task2.h"
#include <string>
#include <sstream>
using namespace std;

Keeper keeper;
void Zadanie1Menu();
void EditGroup();
void Zadanie2Menu();
void InvalidInput(const string& input); //проверка на ввод только чисел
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
		try {
			InvalidInput(choice);
			switch (stoi(choice)) {
			case 1:
				Zadanie1Menu();
				break;
			case 2:
				ProcessingFile();
				break;
			case 0:
				break;
			default:
				cout << "Choose number from 0 to 2 (0 - exit)!!!" << endl;
				break;
			}
		}
		catch (const Exceptions& ex) { cout << ex.GetMessge() << endl; }
		cin.ignore();
	} while (choice != "0");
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
		cout << "[4] Delete Group" << endl;
		cout << "[5] Print Students with average >4.0" << endl;
		cout << "[0] Back" << endl;
		cout << "Enter your choice: ";
		getline(cin, choice);
		try {
			InvalidInput(choice);
			switch (stoi(choice)) {
			case 1: {
				string subjects, number;
				cout << "Enter number of the group: ";
				getline(cin, number);
				cout << endl;
				cout << "Enter Group's subject(s): ";
				getline(cin, subjects);
				cout << endl;
				try {
					keeper.SetArrayGroup(subjects, stoi(number));
				}
				catch (const Exceptions& ex) {
					cout << ex.GetMessge() << endl;
				}
				break;
			}
			case 2:
				keeper.PrintGroups();
				break;
			case 3:
				if (keeper.GetSizeKeeper() == 0) {
					cout << "Before Editing, please, add 1 or more group(s)!" << endl;
				}
				else { EditGroup(); }
				break;
			case 4: {
				string number;
				cout << "Enter number of the group: ";
				getline(cin, number);
				InvalidInput(number);
				keeper.DeleteGroup(stoi(number));
				break;
			}
			case 5: {
				keeper.PrintStudents();
				break;
			}
			case 0:
				break;
			default:
				cout << "Choose number from 0 to 4 (0 - exit)!!!" << endl;
				break;
			}
		}
		catch (const Exceptions& ex) { cout << ex.GetMessge() << endl; }
		cin.ignore();
	} while (choice != "0");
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
		try {
			string number;
			if (choice != "0") {
				InvalidInput(choice);
				cout << "Enter number of the group: ";
				getline(cin, number);
				InvalidInput(number);
			}
			switch (stoi(choice)) {
			case 1: {
				try {
					keeper.FindGroup(stoi(number), stoi(choice));
				}
				catch (const Exceptions& ex) {
					cout << ex.GetMessge() << endl;
				}
				break;
			}
			case 2:
				try {
					keeper.FindGroup(stoi(number), stoi(choice));
				}
				catch (const Exceptions& ex) {
					cout << ex.GetMessge() << endl;
				}
				break;
			case 3:
				try {
					keeper.FindGroup(stoi(number), stoi(choice));
				}
				catch (const Exceptions& ex) {
					cout << ex.GetMessge() << endl;
				}
				break;
			case 0:
				break;
			default:
				cout << "Choose number from 0 to 3 (0 - exit)!!!" << endl;
				break;
			}
		}
		catch (const Exceptions& ex) { cout << ex.GetMessge() << endl; }
		cin.ignore();
	} while (choice != "0");
}

void Zadanie2Menu()
{
}

void InvalidInput(const string& input)
{
	if (input.find_first_not_of("0123456789") != std::string::npos) {
		throw Exceptions{ "Input must include only numbers!" };
	}
	if (input == "") {
		throw Exceptions{ "Input must include only numbers!" };
	}
}
