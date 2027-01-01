#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <atomic>
#include <cstdio>
#include <limits.h>
#include <algorithm>
#include <cctype>
#include "clsHashTable.h"
#include "version.h"
#include "Edge.hpp"
#include "Graph.hpp"

#if defined(_WIN32) || defined(_WIN64)
	#define popen _popen
	#define exe "SLOP_WINDOWS"
#elif defined(__linux__)
	#include <unistd.h>
	#define exe "SLOP_LINUX"
#elif defined(__freebsd__)
	#include <unistd.h>
	#define exe "SLOP_FREEBSD"
#endif

class Slop
{
	inline static const std::string slop_state_filename = ".slop_state"; //file that contains all recipes hashes
	struct List
	{
		std::string compiler;
		std::string flags;
		std::string compiler_flags;
		std::string linker_flags;
		std::string host_platform;
		std::string target_platform;
		std::string architecture;
		std::vector <std::string> sourcefilelist;
		std::vector <std::string> ObjectFileList;
		std::vector <std::string> Extensions;
		std::vector <std::string> Dependencies;
		std::vector <std::string> Linker_Files;
		bool is_static_lib = false;
		bool is_shared_lib = false;
		std::string build_command;
		std::string gen_command; //future
		std::string Node_Build_Command;
		std::string build_flags;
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
	const std::string version = "0.8.2";
	std::vector<List> ListVec;
	std::vector<std::string> splitstring(std::string line);
	clsHashTable <std::filesystem::path , Node*> Registry_Table;	
	clsGraph <std::string>* dep_graph;
	std::vector <int> indices;	
	std::vector <std::string> directories;
	std::vector <std::string> files;
	std::vector <std::string> commands;
	std::vector <std::vector<std::string>> arguments;

	void GetSource();

	std::vector <std::string> GetObject(std::vector <std::string> source , std::vector <std::string> extensions = {});
	
	std::vector<std::string> GetDep(std::string filename);
	
	public:

		Slop();
		
		Slop(std::string filename);
		
		std::vector <std::string> CheckDir(std::vector <std::string> source , std::vector <std::string> extensions = {});

		int Compile();

		int Link();	
		
		int Build();
		
		int Clean(std::string what = "");
		
		int Run();

		int BuildDepGraph();

		void Set_Config(std::string filename);

		int Upgrade();		
		
		void Version();
};
