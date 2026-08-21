#pragma once
#include <iostream>
#include <filesystem>
#include <vector>
#include <fstream>
#include <sstream>
#include <atomic>

class Slop
{
	//std::string command;
	std::string compiler;
	std::string flags;
	std::vector<std::string> sourcefilelist;
	std::vector<std::string> ObjectFileList;
	//std::vector<std::string> DepList;
	std::string configfile;
	std::string output;
	bool checkcalled;
	const std::string version = "1.7";

	std::vector<std::string> splitstring(std::string line);

	std::vector <std::string> GetSource();

	void GetObject();
	
	std::vector<std::string> GetDep(std::string filename);
	
	public:

		Slop();
		
		Slop(std::string filename);
		
		void CheckDir();

		int Compile();

		int Link();	
		
		int Build();
		
		int Clean();
		
		int Run();

		void Version();
};
