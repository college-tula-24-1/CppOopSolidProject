#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <exception>
#include <string>

typedef std::pair<std::string, std::string> productData;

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

//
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


//
class Product
{
	std::string name;
	int price;
public:
	Product(std::string name, int price)
		: name{ name }, price{ price } {}

	std::string Name() const { return name; }
	int Price() const { return price; }

	friend std::ostream& operator<<(std::ostream& out, const Product& product)
	{
		out << "Product name: " << product.name << ", price: " << product.price;
		return out;
	}
};

class StringLib : public std::string
{
public:
	static std::string Trim(std::string str)
	{
		const char* WhiteSpaceChars = " \t\v\n";
		str.erase(0, str.find_first_not_of(WhiteSpaceChars));
		str.erase(str.find_last_not_of(WhiteSpaceChars) + 1);
		return str;
	}
};

class ProductStore
{
	std::vector<Product*> products;
public:
	void Process()
	{
		// input product:
		std::string name;
		std::string priceStr;
		int price;

		std::cout << "Input product name: ";
		std::cin >> name;
		std::cout << "Input product price: ";
		std::cin >> priceStr;

		// validation:
		// validation name. not empty. clear starting ending spaces
		name = StringLib::Trim(name);
		if (!name.length())
			throw new std::exception("Name of products is empty");

		// validation price. price is integer number
		try
		{
			if (!StringLib::Trim(priceStr).length())
				throw 1;

			price = std::stoi(priceStr);
			if (price < 0)
				throw 1;
		}
		catch (...)
		{
			throw new std::exception("Price of product is invalid format");
		}

		// add to vector
		products.push_back(new Product(name, price));

		// save to file
		std::ofstream file("products.data", std::ios::out);
		for (Product* product : products)
			file << *product << "\n";
		file.close();
	}
};


class IReader
{
public:
	virtual productData Read() = 0;
};

class IValidator
{
public:
	virtual bool IsValid(productData data) = 0;
};

class ICreator
{
public:
	virtual Product* Create(productData data) = 0;
};

class ISaver
{
public:
	virtual void Save(std::vector<Product*> products, std::string file) = 0;
};


class ProductStoreRefactor
{
	std::vector<Product*> products;

	IReader* reader;
	IValidator* validator;
	ICreator* creator;
	ISaver* saver;

public:
	ProductStoreRefactor(
		IReader* reader,
		IValidator* validator,
		ICreator* creator,
		ISaver* saver)
		: reader{ reader }, 
		validator{ validator }, 
		creator{ creator }, 
		saver{ saver } {}

	void Process()
	{
		auto data = reader->Read();
		if (!validator->IsValid(data))
			throw new std::exception("Data of product invalid");
		
		auto product = creator->Create(data);
		products.push_back(product);
		saver->Save(products, "products.data");
	}
};


class ConsoleReader : public IReader
{
public:
	productData Read() override
	{
		productData data;

		std::cout << "Input product name: ";
		std::cin >> data.first;
		std::cout << "Input product price: ";
		std::cin >> data.second;

		return data;
	}
};

class ProductValidator : public IValidator
{
public:
	bool IsValid(productData data) override
	{
		std::string name = data.first;
		std::string priceStr = data.second;
		int price;

		name = StringLib::Trim(name);
		if (!name.length())
			return false;

		// validation price. price is integer number
		try
		{
			if (!StringLib::Trim(priceStr).length())
				throw 1;

			price = std::stoi(priceStr);
			if (price < 0)
				throw 1;
		}
		catch (...)
		{
			return false;
		}

		return true;
	}
};

class ProductCreator : public ICreator
{
public:
	Product* Create(productData data) override
	{
		std::string name = StringLib::Trim(data.first);
		int price = std::stoi(StringLib::Trim(data.second));
		return new Product(name, price);
	}
};

class ProductXmlSaver : public ISaver
{
public:
	void Save(std::vector<Product*> products, std::string fileName) override
	{
		std::ofstream file(fileName, std::ios::out);

		file << "<products>\n";
		
		for (auto product : products)
		{
			file << "\t<product>\n";
			file << "\t\t<name>" << product->Name() << "</name>\n";
			file << "\t\t<price>" << product->Price() << "</price>\n";
			file << "\t</product>\n";
		}

		file << "</products>\n";

		file.close();
	}
};

class ProductJsonSaver : public ISaver
{
public:
	void Save(std::vector<Product*> products, std::string fileName) override
	{
		std::ofstream file(fileName, std::ios::out);

		file << "products: [\n";

		for (auto product : products)
		{
			file << "product: {\n";
			file << "\tname: " << product->Name() << ",\n";
			file << "\tprice: " << product->Price() << ",\n";
			file << "},\n";
		}

		file << "]\n";

		file.close();
	}
};
