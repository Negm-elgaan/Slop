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

