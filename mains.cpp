#include <iostream>
#include "Slop.h"
//NOTE build.txt must come like this
//source=example1.cpp example2.cpp example3.cpp etc
//output=something 
int main(int argc , char* argv[])
{
	Slop SlopBuilder;
	if (argc > 1)
	{
		if (std::string(argv[1]) == "clean")
		{
			if (argc > 2)
			{
				if (std::string(argv[2]) == "dep")
				{
					if (SlopBuilder.Clean("dep") == 0)
					{
	
						return 0;
					}
				}

				else if (std::string(argv[2]) == "obj")
				{
					if (SlopBuilder.Clean("obj") == 0)
					{
	
						return 0;
					}
				}

				else if (std::string(argv[2]) == "output")
				{
					if (SlopBuilder.Clean("output") == 0)
					{
	
						return 0;
					}
				}

				else
				{
					std::cout << "Wrong Argument!\n";
					std::cout << "\nbuild failed!\n";
				
					return -1;
				}
			}

			else
			{
				if (SlopBuilder.Clean() == 0)
				{
	
					return 0;
				}
			}
			
			return -1;
		}
		
		if (std::string(argv[1]) == "run")
		{
			
			if (SlopBuilder.Run() == 0)
			{
				
				return 0;
			}
			
			return -1;
		}
		
		if (std::string(argv[1]) == "--version")
		{
			
			SlopBuilder.Version();
			
			return 0;
		}

		if (std::string(argv[1]) == "rebuild")
		{
			
			if (SlopBuilder.Clean() == 0)
			{
				if (SlopBuilder.Build() == 0)
				{
					std::cout << "\nbuild finished successfully!\n";
					
					return 0;
				}
				std::cout << "\nbuild failed!\n";
				
				return -1;
			}
			std::cout << "\nbuild failed!\n";
			return -1;
		}

		if (std::string(argv[1]) == "compile")
		{
			
			if (SlopBuilder.Compile() == 0)
			{
				std::cout << "\ncompilation finished successfully!\n";
				
				return 0;
			}
			std::cout << "\ncompilation failed!\n";
			
			return -1;
		}

		if (std::string(argv[1]) == "link")
		{
			
			if (SlopBuilder.Link() == 0)
			{
				std::cout << "\nLinking finished successfully!\n";
				return 0;
			}
			std::cout << "\nLinking failed!\n";
			
			return -1;
		}

		if (std::string(argv[1]) == "--upgrade")
		{
			int result = SlopBuilder.Upgrade();
			if (result == 1)
			{
				std::cout << "\nUpgraded successfully!\n";
				return 1;
			}
			if (result == 0)
			{
				std::cout << "\nAll up to date!\n";
				return 0;
			}
			std::cout << "\nUpgrade failed!\n";
			
			return -1;
		}

		if (std::string(argv[1]) == "build")
		{
			if (argc > 2)
			{
				SlopBuilder.Set_Config(std::string(argv[2]));
			}

			else
			{
				std::cout << "Error missing argument filename to build from! \n";
				std::cout << "\nbuild failed!\n";
				
				return -1;
			}
		}
	}
	
	if (SlopBuilder.Build() == 0)
	{
		std::cout << "\nbuild finished successfully!\n";
		return 0;
	}
	std::cout << "\nbuild failed!\n";
	return -1;
}

