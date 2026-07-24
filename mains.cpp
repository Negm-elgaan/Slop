#include <iostream>
#include "Slop.h"
//NOTE build.txt must come like this
//source=example1.cpp example2.cpp example3.cpp etc
//output=something 
int main()
{
	Slop* SlopBuilder = new Slop("build.txt");
	if (SlopBuilder->Build() == 0)
	{
		std::cout << "\nbuild finished successfully!\n";
		return 0;
	}
	std::cout << "\nbuild failed!\n";
	return -1;
}

