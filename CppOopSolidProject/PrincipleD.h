#pragma once
#include <iostream>

class IPrinter
{
public:
	virtual void Print(std::string text) = 0;
};

class Employee
{
	std::string name;
	IPrinter* printer;
public:
	Employee(std::string name) : name{ name } {}
	std::string& Name() { return this->name; }

	void SetPrinter(IPrinter* printer)
	{
		this->printer = printer;
	}

	void Print();
};

class PrinterConsole : public IPrinter
{
public:
	void Print(std::string text) override
	{
		std::cout << text << "\n";
	}
};

void Employee::Print()
{
	this->printer->Print(name);
}
