// CppOopSolidProject.cpp 
//
#include <iostream>
#include <exception>

#include "PrincipleS.h"
#include "PrincipleL.h"
#include "PrincipleD.h"

bool TestReqtangle(Rectangle* rectangle, int width, int height, int result);

void AccountInit(Account* accaunt, int capital);


int main()
{
    /*Rectangle* rectangle = new Square();
    std::cout << std::boolalpha << TestReqtangle(rectangle, 5, 10, 50);*/

    //Account* account = new MicroAccount();
    //AccountInit(account, 5000);

    Employee* employee = new Employee("Bobby");
    employee->SetPrinter(new PrinterConsole());
}

bool TestReqtangle(Rectangle* rectangle, int width, int height, int result)
{
    rectangle->SetWidth(width);
    rectangle->SetHeight(height);

    return rectangle->Area() == result;
}

void AccountInit(Account* accaunt, int capital)
{
    accaunt->SetCapital(capital);
}
