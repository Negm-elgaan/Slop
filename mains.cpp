#include <iostream>
#include "Slop.h"
//NOTE build.txt must come like this
//source=example1.cpp example2.cpp example3.cpp etc
//output=something 
int main(int argc , char* argv[])
{
	Slop* SlopBuilder;
	if (argc > 1)
	{
		if (std::string(argv[1]) == "clean")
		{
			SlopBuilder = new Slop();
			if (SlopBuilder->Clean() == 0)
			{
				delete SlopBuilder;
				return 0;
			}
			delete SlopBuilder;
			return -1;
		}
		
		if (std::string(argv[1]) == "run")
		{
			SlopBuilder = new Slop();
			if (SlopBuilder->Run() == 0)
			{
				delete SlopBuilder;
				return 0;
			}
			delete SlopBuilder;
			return -1;
		}
		
		if (std::string(argv[1]) == "--version")
		{
			SlopBuilder = new Slop();
			SlopBuilder->Version();
			delete SlopBuilder;
			return 0;
		}

		if (std::string(argv[1]) == "rebuild")
		{
			SlopBuilder = new Slop();
			if (SlopBuilder->Clean() == 0)
			{
				if (SlopBuilder->Build() == 0)
				{
					std::cout << "\nbuild finished successfully!\n";
					delete SlopBuilder;
					return 0;
				}
				std::cout << "\nbuild failed!\n";
				delete SlopBuilder;
				return -1;
			}
			std::cout << "\nbuild failed!\n";
			delete SlopBuilder;
			return -1;
		}

		if (std::string(argv[1]) == "compile")
		{
			if (std::filesystem::exists("build.txt"))
			{
				SlopBuilder = new Slop("build.txt");
			}
			else
			{
				SlopBuilder = new Slop();
			}
			SlopBuilder = new Slop();
			if (SlopBuilder->Compile() == 0)
			{
				std::cout << "\ncompilation finished successfully!\n";
				delete SlopBuilder;
				return 0;
			}
			std::cout << "\ncompilation failed!\n";
			delete SlopBuilder;
			return -1;
		}

		if (std::string(argv[1]) == "link")
		{
			if (std::filesystem::exists("build.txt"))
			{
				SlopBuilder = new Slop("build.txt");
			}
			else
			{
				SlopBuilder = new Slop();
			}
			if (SlopBuilder->Link() == 0)
			{
				std::cout << "\nLinking finished successfully!\n";
				delete SlopBuilder;
				return 0;
			}
			std::cout << "\nLinking failed!\n";
			delete SlopBuilder;
			return -1;
		}
	}
	if (std::filesystem::exists("build.txt"))
	{
		SlopBuilder = new Slop("build.txt");
	}
	else
	{
		SlopBuilder = new Slop();
	}
	if (SlopBuilder->Build() == 0)
	{
		std::cout << "\nbuild finished successfully!\n";
		delete SlopBuilder;
		return 0;
	}
	std::cout << "\nbuild failed!\n";
	delete SlopBuilder;
	return -1;
}

