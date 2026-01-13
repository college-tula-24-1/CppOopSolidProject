#pragma once
#include <iostream>

class IAnimal
{
public:
	virtual void Walk() = 0;
	virtual void Fly() = 0;
	virtual void Swim() = 0;
};

class IWalkable
{
public:
	virtual void Walk() = 0;
};

class IFlyable
{

};

class Dog : public IAnimal
{
public:
	void Walk() override { /* */ }
	void Fly() override {}
	void Swim() override { /* */ }
};

