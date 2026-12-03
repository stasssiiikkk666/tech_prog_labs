#pragma once
#include <iostream>
#include <string>
#include <exception>

class Exceptions {
private:
	std::string message;
public:
	Exceptions(std::string message) : message{ message } {};
	std::string GetMessge() const { return message; }
};