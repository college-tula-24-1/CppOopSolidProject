#pragma once
#include <iostream>

class Discount
{
public:
	virtual double getDiscount(double amount)
	{
		return amount * 0.1;
	}

	/*double getDiscount(double amount, std::string client)
	{
		if (client == "vip")
			return amount * 0.3;

		return amount * 0.1;
	}*/
};

class VipDiscount : public Discount
{
public:
	double getDiscount(double amount) override
	{
		return amount * 0.3;
	}
};


// 
class Order
{
public:
	virtual void Payment() = 0;
};

class CashOrder : public Order
{
public:
	void Payment() override
	{
		std::cout << "Cash payment\n";
	}
};

class CardOrder : public Order
{
public:
	void Payment() override
	{
		std::cout << "Card payment\n";
	}
};

class CryptoOrder : public Order
{
public:
	void Payment() override
	{
		std::cout << "Crypto payment\n";
	}
};

class IPayment
{
public:
	virtual void Pay() = 0;
};

class OrderSecond
{
	IPayment* payment;
public:
	OrderSecond(IPayment* payment)
		: payment{ payment } {}

	void Payment()
	{
		payment->Pay();
	}
};

class CashPayment : public IPayment
{
public:
	void Pay() override
	{
		std::cout << "Cash payment\n";
	}
};

class CardPayment : public IPayment
{
public:
	void Pay() override
	{
		std::cout << "Card payment\n";
	}
};
class CryptoPayment : public IPayment
{
public:
	void Pay() override
	{
		std::cout << "Crypto payment\n";
	}
};