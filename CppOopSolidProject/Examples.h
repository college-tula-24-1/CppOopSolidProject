#pragma once
#include "PrincipleS.h"

class Examples
{
public:
	static void PrincipleSExample()
	{
        /*std::string str = "    Hello world    ";
        std::cout << "---" << StringLib::Trim(str) << "---\n";*/

        //ProductStore store;
        ProductStoreRefactor store(new ConsoleReader(),
            new ProductValidator(),
            new ProductCreator(),
            new ProductJsonSaver());

        do
        {
            char answer;
            std::cout << "Input products <y>, or exit <n>?";
            std::cin >> answer;
            if (answer == 'n') break;

            try
            {
                store.Process();
            }
            catch (std::exception* ex)
            {
                std::cout << ex->what();
            }

        } while (true);
	}
};

