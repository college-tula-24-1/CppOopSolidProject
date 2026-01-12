#pragma once
#include <iostream>
#include <vector>

// Single Responsibility Principle
class Book
{
	std::string title;
	std::string author;
public:
	Book(std::string title, std::string author = "")
		: title{ title }, author{ author } {};
	
	std::string& Title() { return title; }
	std::string& Author() { return author; }

	//void SaveToFile()
	//{
	//	// 
	//}
	//void OpenFromFile() {}
};

class BookFile
{
public:
	void SaveToFile(Book book)
	{
		// 
	}
	Book OpenFromFile() 
	{
		//
	}
};

class PdfDocument
{
	std::string text;
public:
	void GoToFirstPage() {};
	void GoToLastPage() {};
	void GoToPage(int page) {};

	//void Print() {};
};

class PdfPrinter
{
public:
	void PrintDocument(PdfDocument document) {}
};

class Product
{
	std::string name;
	int price;
public:
	Product(std::string name, int price)
		: name{ name }, price{ price } {}
	friend std::ostream& operator<<(std::ostream& out, const Product& product)
	{
		out << "Product name: " << product.name << ", price: " << product.price;
		return out;
	}
};

class ProductStore
{
	std::vector<Product> products;
public:
	void Process()
	{
		// input product:
		std::string name;
		std::string price;

		std::cout << "Input product name: ";
		std::cin >> name;
		std::cout << "Input product price: ";
		std::cin >> price;

		// validation:
		
		// validation name. not empty. clear starting ending spaces
		// validation price. price is integer number

		// add to vector

		// save to file
	}
};



