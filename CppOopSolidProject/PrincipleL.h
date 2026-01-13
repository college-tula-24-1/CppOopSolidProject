#pragma once
#include <exception>

class Rectangle
{
protected:
	int width;
	int height;
public:
	virtual int GetWidth() { return width; }
	virtual int GetHeight() { return height; }

	virtual void SetWidth(int value)
	{
		width = value;
	}
	virtual void SetHeight(int value)
	{
		height = value;
	}

	int Area()
	{
		return width * height;
	}
};

class Square : public Rectangle
{
public:
	void SetWidth(int value) override
	{
		width = value;
		height = value;
	}
	void SetHeight(int value) override
	{
		height = value;
		width = value;
	}
};


//
class Account
{
protected:
	int capital;
public:
	Account(int value)
	{
		if(value < 100)
			throw new std::exception("capital incorrect");
		capital = value
	}

	int GetCapital() const { return capital; }

	virtual void SetCapital(int value)
	{
		if (value < 100)
			throw new std::exception("capital can't negative");
		capital = value;
	}

	virtual double GetInterest(int month, int rate)
	{
		// pred conditional
		if (month < 1 || month > 12 || rate < 0)
			throw new std::exception("Invalid data");
		
		double result = capital;
		for (int m{}; m < month; m++)
			result += result * rate / 100;

		// post conditional
		if (capital > 1000)
			result += 100;

		return result;
	}
};

class MicroAccount : public Account
{
public:
	MicroAccount(int value) : Account(value) {}
	
	void SetCapital(int value) override
	{
		if (value < 0)
			throw new std::exception("capital can't negative");
		if(value > 1000)
			throw new std::exception("capital can't more than 1000");
		capital = value;
	}

	double GetInterest(int month, int rate) override
	{
		// pred conditional
		if (month < 1 || month > 12 || rate < 0)
			throw new std::exception("Invalid data");

		double result = capital;
		for (int m{}; m < month; m++)
			result += result * rate / 100;

		return result;
	}
};
