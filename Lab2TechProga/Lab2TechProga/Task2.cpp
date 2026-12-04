#include <fstream>
#include <iostream>
#include<sstream>
#include <iostream>
#include "Task2.h"
using namespace std;

void ProcessingFile() {
	std::ifstream in("text.txt");
	std::ofstream out("formatText.txt");

	std::string line;


	if (in.is_open()) {
		while (getline(in, line)) {
			int i = 0;
			string word1, word2, separator;
			size_t  posSeparator = 0, beginWord = 0, endingCouple = 0;
			string middleStr = "";
			while (endingCouple < line.length()) {
				posSeparator = line.find_first_of(" ,!;:()-+=/?\"|<>.", posSeparator);
				beginWord = line.find_first_not_of(" ,!;:()-+=/?\"|<>.", beginWord);

				if (beginWord == string::npos && posSeparator == string::npos) { break; } //вообще нет ни слова ни разделителя
				else if (posSeparator == string::npos) { //слово без разделителя
					middleStr = middleStr + line.substr(beginWord, line.length() - beginWord);
					break;
				}
				else if (beginWord == string::npos) { // слово с разделителем
					middleStr = middleStr + line.substr(posSeparator, line.length() - posSeparator);
					break;
				}
				else {
					word1 = line.substr(beginWord, posSeparator - beginWord);

					beginWord = line.find_first_not_of(" ,!;:()-+=/?\"|<>.", posSeparator);
					if (beginWord == string::npos) {
						separator = line.substr(posSeparator, line.length() - posSeparator);
						middleStr = middleStr + word1 + separator;
						break;
					}
					else {
						separator = line.substr(posSeparator, beginWord - posSeparator);
						posSeparator = line.find_first_of(" ,!;:()-+=/?\"|<>.", beginWord);
						if (posSeparator == string::npos) {
							word2 = line.substr(beginWord, line.length() - beginWord);
							middleStr = middleStr + word2 + separator + word1;
							break;
						}
						else {
							word2 = line.substr(beginWord, posSeparator - beginWord);
							middleStr = middleStr + word2 + separator + word1;

							beginWord = line.find_first_not_of(" ,!;:()-+=/?\"|<>.", posSeparator);

							if (beginWord == string::npos) {
								separator = line.substr(posSeparator, line.length() - posSeparator);
								middleStr = middleStr + separator;
								break;
							}

							else {
								separator = line.substr(posSeparator, beginWord - posSeparator);
								middleStr = middleStr + separator;

								posSeparator = beginWord;
								endingCouple = posSeparator - 1;
							}
						}
					}
				}
			}

			if (out.is_open()) {
				out << middleStr << "\n";
				cout << "Text was successfully formated. You can watch result in formatText.txt" << endl;
			}
			else {
				cout << "Can't open the formatText.txt";
			}
		}
	}
	else {
		cout << "Can't open the text.txt";
	}
	in.close();
	out.close();
}