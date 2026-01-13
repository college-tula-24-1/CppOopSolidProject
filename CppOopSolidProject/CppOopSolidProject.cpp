// CppOopSolidProject.cpp 
//
#include <iostream>
#include <exception>

#include "PrincipleS.h"
#include "PrincipleL.h"

bool TestReqtangle(Rectangle* rectangle, int width, int height, int result);

void AccountInit(Account* accaunt, int capital);


int main()
{
    /*Rectangle* rectangle = new Square();
    std::cout << std::boolalpha << TestReqtangle(rectangle, 5, 10, 50);*/

    Account* account = new MicroAccount();
    AccountInit(account, 5000);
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
