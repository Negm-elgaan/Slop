#pragma once
#include <iostream>
#include <filesystem>
#include <vector>
#include <fstream>
#include <sstream>

class Slop
{
	std::string command;
	std::vector<std::string> sourcefilelist;
	std::vector<std::string> ObjectFileList;
	std::vector<std::string> DepList;
	std::string configfile;
	std::string output;

	std::vector<std::string> splitstring(std::string line)
	{
		std::vector <std::string> vstring;
		
		int vecindex = 0;
		bool firstocc = false;
		

		for (int i = 0 ; i < line.size() ; i++)
		{
			if (line[i] == ' ' || line[i] == '\t' || line[i] == '\n' || line[i] == '\\')
			{
				if (!firstocc)
				{
					firstocc = true;
					vecindex++;
				}
				continue;
			}
			else
			{
				if (firstocc)
				{
					firstocc = false;
				}
				if (vecindex >= vstring.size())
				{
					vstring.push_back("");
				}
				vstring[vecindex] += line[i];
			}
		}

		return vstring;
	}

	std::vector <std::string> GetSource()
	{
		if (configfile == "")
		{
			for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::current_path()))
			{
				if (entry.is_regular_file())
				{
					if (entry.path().extension() == ".cpp")
					{
						sourcefilelist.push_back(entry.path().filename().string());
					}
				}
			}
			output = std::filesystem::current_path().filename().string();
			return sourcefilelist;
		}
		std::ifstream file(configfile);
		std::string line;
		if (file.is_open())
		{
			std::stringstream buffer;
			buffer << file.rdbuf();
			line = buffer.str();
		}
		output = line.substr(line.find("output=") + 7);
		output = output.substr(0 , output.find("\n"));
		line  = line.substr(0 , line.find("output=") - 1);
		line = line.substr(line.find("source=") + 7);
		return splitstring(line);
	}

	void GetObject()
	{
		ObjectFileList.resize(sourcefilelist.size());
		for (int i = 0 ; i < sourcefilelist.size() ; i++)
		{
			ObjectFileList[i] = sourcefilelist[i];
			ObjectFileList[i].replace(ObjectFileList[i].find(".cpp") + 1 , 3 ,"o");
		}
	}
	
	std::vector<std::string> GetDep(std::string filename)
	{
		std::ifstream file(filename);
		std::string line;
		if (file.is_open())
		{
			std::stringstream buffer;
			buffer << file.rdbuf();
			line = buffer.str();
		}

		line = line.substr(line.find(":")  + 2);
		line = line.substr(0 , line.find("\n"));
		return splitstring(line);
	}
	
	public:

		Slop()
		{
			configfile = "";
		}		
		
		Slop(std::string filename)
		{
			//sourcefilename = filename;
			//ObjectFileName = sourcefilename;
			//ObjectFileName.replace(ObjectFileName.find(".cpp") + 1 , 3 , "o"); 
			//command = "g++ -MMD -MP -c " + sourcefilename + " -o " + ObjectFileName;
			configfile = filename;
		}

		int Build()
		{
			sourcefilelist = GetSource();
			GetObject();
			std::string compile = "clang++ -MMD -MP -c ";
			for (int i = 0 ; i < sourcefilelist.size(); i++)
			{
				if (!std::filesystem::exists(ObjectFileList[i]))
				{
					command = compile + sourcefilelist[i] + " -o " + ObjectFileList[i];
					int result = std::system(command.c_str());
					if (result != 0)
					{
						return -1;
					}
				}
				
				else
				{
					std::string depfilename = sourcefilelist[i];
					depfilename.replace(depfilename.find(".cpp") + 1 , 3 ,"d");
					DepList = GetDep(depfilename);
					for (int j = 0 ; j < DepList.size() ; j++)
					{
						auto deptimestamp = std::filesystem::last_write_time(DepList[j]);
						auto objtimestamp = std::filesystem::last_write_time(ObjectFileList[i]);

						if (deptimestamp > objtimestamp)
						{
							command = compile + sourcefilelist[i] + " -o " + ObjectFileList[i];
							int result = std::system(command.c_str());
							if (result != 0)
							{
								return -1;
							}
							break;
						}
					}
					//auto sourcetimestamp = std::filesystem::last_write_time(sourcefilelist[i]);
					
				}
			}
			if (std::filesystem::exists(output))
			{
				auto exetimestamp = std::filesystem::last_write_time(output);

				for (int i = 0 ; i < ObjectFileList.size() ; i++) 
				{
					auto objtimestamp = std::filesystem::last_write_time(ObjectFileList[i]);

					if (objtimestamp > exetimestamp)
					{
						command = "clang++ ";
						for (int i = 0 ; i < ObjectFileList.size() ; i++)
						{
							command += ObjectFileList[i] + " ";
						}
						
						command += "-o " + output;
						int result = std::system(command.c_str());
						if (result == 0)
						{
							return 0;
						}

						return -1;
					}
				}
				
				return 0;
			}

			else
			{
				command = "clang++ ";
				for (int i = 0 ; i < ObjectFileList.size() ; i++)
				{
					command += ObjectFileList[i] + " " ;
				}

				command += "-o " + output;
			     	int result = std::system(command.c_str());
		       		if (result == 0)
			 	{
					return 0;
				}
				
				return -1;	
			}

		}	
};
