#pragma once
#include <iostream>
#include <filesystem>
#include <vector>
#include <fstream>
#include <sstream>
#include <atomic>
#include <cstdio>
#include <unistd.h>
#include <limits.h>

class Slop
{
	struct List
	{
		std::string compiler;
		std::string flags;
		std::vector<std::string> sourcefilelist;
		std::vector<std::string> ObjectFileList;
		std::string output;
	};
	//std::string command;
	std::string compiler;
	std::string flags;
	std::vector<std::string> sourcefilelist;
	std::vector<std::string> ObjectFileList;
	//std::vector<std::string> DepList;
	std::string configfile;
	std::string output;
	bool checkcalled;
	const std::string version = "2.0";
	std::vector<List> ListVec;
	const std::string BUILD_SHA = "358216bb26d769880c59c3609f6477137e5b00cb";
	std::vector<std::string> splitstring(std::string line);

	void GetSource();

	std::vector <std::string> GetObject(std::vector <std::string> source);
	
	std::vector<std::string> GetDep(std::string filename);
	
	public:

		Slop();
		
		Slop(std::string filename);
		
		std::vector <std::string> CheckDir(std::vector <std::string> source);

		int Compile();

		int Link();	
		
		int Build();
		
		int Clean();
		
		int Run();

		int Upgrade();		
		
		void Version();
};
