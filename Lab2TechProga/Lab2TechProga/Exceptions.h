#pragma once
#include <iostream>
#include <string>
#include <exception>

class Exceptions {
private:
	std::string message;
public:
	std::string GetMessge() { return message; }
};