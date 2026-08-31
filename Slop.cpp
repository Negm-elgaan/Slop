#include "Slop.h"

std::vector<std::string> Slop::splitstring(std::string line)
{
	std::vector <std::string> vstring;
		
	int vecindex = 0;
	bool firstocc = false;
		

	for (int i = 0 ; i < line.size() ; i++)
	{
		if (line[i] == ' ' || line[i] == '\t' || line[i] == '\n' /*|| line[i] == '\\'*/ || line[i] == '\r')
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

std::vector <std::string> Slop::GetSource()
{
	sourcefilelist.clear();
	ObjectFileList.clear();
	//DepList.clear();
	if (configfile == "")
	{
		for (const auto& entry : std::filesystem::recursive_directory_iterator(std::filesystem::current_path()))
		{
			if (entry.is_regular_file())
			{
				if (entry.path().extension() == ".cpp")
				{
					sourcefilelist.push_back(std::filesystem::relative(entry.path()).string());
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
	size_t pos = line.find("flags=");
	if (pos != std::string::npos)
	{
		flags = line.substr(pos + 6);
		flags = flags.substr(0 , flags.find("\n"));
	}
	pos = line.find("compiler=");
	if (pos != std::string::npos)
	{
		compiler = line.substr(pos + 9);
		compiler = compiler.substr(0 , compiler.find("\n"));
	}
	line  = line.substr(0 , line.find("output=") - 1);
	line = line.substr(line.find("source=") + 7);
	return splitstring(line);
}

void Slop::GetObject()
{
	ObjectFileList.resize(sourcefilelist.size());
	for (int i = 0 ; i < sourcefilelist.size() ; i++)
	{
		ObjectFileList[i] = sourcefilelist[i];
		ObjectFileList[i].replace(ObjectFileList[i].find(".cpp") + 1 , 3 ,"o");
	}
}
	
std::vector<std::string> Slop::GetDep(std::string filename)
{
	std::ifstream file(filename);
	std::string line;
	if (file.is_open())
	{
		std::stringstream buffer;
		buffer << file.rdbuf();
		line = buffer.str();
	}
	size_t pos = line.find(":");
	if (pos == std::string::npos)
	{
		return {};
	}
	
	line = line.substr(pos + 2);
	line = line.substr(0 , line.find("\n"));
	return splitstring(line);
}

Slop::Slop()
{
	if (std::filesystem::exists("build.txt"))
	{
		configfile = "build.txt";
		compiler = "";
		flags = "";
		checkcalled = false;
	}
	else
	{
		configfile = "";
		compiler = "";
		flags = "";
		checkcalled = false;
	}
	
}

/*
Slop::Slop()
{
		configfile = "";
		compiler = "";
		flags = "";
		checkcalled = false;	
}
*/

Slop::Slop(std::string filename)
{
	//sourcefilename = filename;
	//ObjectFileName = sourcefilename;
	//ObjectFileName.replace(ObjectFileName.find(".cpp") + 1 , 3 , "o"); 
	//command = "g++ -MMD -MP -c " + sourcefilename + " -o " + ObjectFileName;
	configfile = filename;
		compiler = "";
		flags = "";
		checkcalled = false;
}

void Slop::CheckDir()
{
	std::vector <std::string> Expanded;
	for (int i = 0 ; i < sourcefilelist.size(); i++)
	{
		std::filesystem::path my_path(sourcefilelist[i]);
		if (std::filesystem::is_directory(my_path))
		{
			for (const auto& entry : std::filesystem::recursive_directory_iterator(my_path))
			{
				if (entry.is_regular_file())
				{
					if (entry.path().extension() == ".cpp")
					{
						Expanded.push_back(std::filesystem::relative(entry.path()).string());
					}
				}
			}
		}
		else
		{
			Expanded.push_back(sourcefilelist[i]);
		}
	}
	
	sourcefilelist = Expanded;
	checkcalled = true;
}

int Slop::Compile()
{
	sourcefilelist = GetSource();
	CheckDir();
	GetObject();
	std::string compile;
	if (!compiler.empty())
	{
		compile = compiler + " -MMD -MP -c ";	
	}
	else
	{
		compile = "clang++ -MMD -MP -c ";
	}
	std::atomic<bool> failed(false);
	#pragma omp parallel for schedule(dynamic)
	for (int i = 0 ; i < sourcefilelist.size(); i++)
	{
		if (failed.load())
		{
    			continue;
		}
		std::string command;
		if (!std::filesystem::exists(ObjectFileList[i]))
		{
			if (!flags.empty())
			{
				command = compile + flags + " " + sourcefilelist[i] + " -o " + ObjectFileList[i];
			}
			else
			{
				command = compile + sourcefilelist[i] + " -o " + ObjectFileList[i];
			}
			int result = std::system(command.c_str());
			if (result != 0)
			{
				//return -1;
				failed = true;
			}
		}
				
		else
		{
			auto sourcetimestamp = std::filesystem::last_write_time(sourcefilelist[i]);
			auto objtimestamp = std::filesystem::last_write_time(ObjectFileList[i]);
			std::string depfilename = sourcefilelist[i];
			depfilename.replace(depfilename.find(".cpp") + 1 , 3 ,"d");
			//DepList = GetDep(depfilename);
			std::vector<std::string> DepList = GetDep(depfilename);
			if (sourcetimestamp > objtimestamp)
			{
				if (!flags.empty())
				{
					command = compile + flags + " " + sourcefilelist[i] + " -o " + ObjectFileList[i];
				}
				else
				{
					command = compile + sourcefilelist[i] + " -o " + ObjectFileList[i];
				}
				int result = std::system(command.c_str());
				if (result != 0)
				{
					//return -1;
					failed = true;
				}

				continue;
			}
			for (int j = 0 ; j < DepList.size() ; j++)
			{
				if (!std::filesystem::exists(DepList[j]))
    				{
        				continue;
    				}
				auto deptimestamp = std::filesystem::last_write_time(DepList[j]);
				

				if (deptimestamp > objtimestamp)
				{
					if (!flags.empty())
					{
						command = compile + flags + " " + sourcefilelist[i] + " -o " + ObjectFileList[i];
					}
					else
					{
						command = compile + sourcefilelist[i] + " -o " + ObjectFileList[i];
					}
					int result = std::system(command.c_str());
					if (result != 0)
					{
						//return -1;
						failed = true;
					}
					break;
				}
			}
		//auto sourcetimestamp = std::filesystem::last_write_time(sourcefilelist[i]);
					
		}
	}

	if (failed.load())
	{
		return -1 ;
	}

	return 0;
}

int Slop::Link()
{
	if (sourcefilelist.empty())
	{
		sourcefilelist = GetSource();
	}
	if (!checkcalled)
	{
		CheckDir();
	}
	if (ObjectFileList.empty())
	{
		GetObject();
	}
	if (std::filesystem::exists(output))
	{
		auto exetimestamp = std::filesystem::last_write_time(output);

		for (int i = 0 ; i < ObjectFileList.size() ; i++) 
		{
			auto objtimestamp = std::filesystem::last_write_time(ObjectFileList[i]);

			if (objtimestamp > exetimestamp)
			{
				std::string command;
				if (!compiler.empty())
				{
					command = compiler + " ";
				}
				else
				{
					command = "clang++ ";
				}
				for (int i = 0 ; i < ObjectFileList.size() ; i++)
				{
					command += ObjectFileList[i] + " ";
				}
						
				command += "-o " + output;
				if (!flags.empty())
				{
					command += " " + flags;
				}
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
		std::string command;
		if (!compiler.empty())
		{
			command = compiler + " ";
		}
		else
		{
			command = "clang++ ";
		}

		for (int i = 0 ; i < ObjectFileList.size() ; i++)
		{
			command += ObjectFileList[i] + " " ;
		}

		command += "-o " + output;
		if (!flags.empty())
		{
			command += " " + flags;
		}
		int result = std::system(command.c_str());
		if (result == 0)
		{
			return 0;
		}
				
		return -1;	
	}

	return 0;
}

int Slop::Build()
{
	/*sourcefilelist = GetSource();
	CheckDir();
	GetObject();
	std::string compile;
	if (!compiler.empty())
	{
		compile = compiler + " -MMD -MP -c ";	
	}
	else
	{
		compile = "clang++ -MMD -MP -c ";
	}
	std::atomic<bool> failed(false);
	#pragma omp parallel for schedule(dynamic)
	for (int i = 0 ; i < sourcefilelist.size(); i++)
	{
		if (failed.load())
		{
    			continue;
		}
		std::string command;
		if (!std::filesystem::exists(ObjectFileList[i]))
		{
			if (!flags.empty())
			{
				command = compile + flags + " " + sourcefilelist[i] + " -o " + ObjectFileList[i];
			}
			else
			{
				command = compile + sourcefilelist[i] + " -o " + ObjectFileList[i];
			}
			int result = std::system(command.c_str());
			if (result != 0)
			{
				//return -1;
				failed = true;
			}
		}
				
		else
		{
			std::string depfilename = sourcefilelist[i];
			depfilename.replace(depfilename.find(".cpp") + 1 , 3 ,"d");
			//DepList = GetDep(depfilename);
			std::vector<std::string> DepList = GetDep(depfilename);
			for (int j = 0 ; j < DepList.size() ; j++)
			{
				if (!std::filesystem::exists(DepList[j]))
    				{
        				continue;
    				}
				auto deptimestamp = std::filesystem::last_write_time(DepList[j]);
				auto objtimestamp = std::filesystem::last_write_time(ObjectFileList[i]);

				if (deptimestamp > objtimestamp)
				{
					if (!flags.empty())
					{
						command = compile + flags + " " + sourcefilelist[i] + " -o " + ObjectFileList[i];
					}
					else
					{
						command = compile + sourcefilelist[i] + " -o " + ObjectFileList[i];
					}
					int result = std::system(command.c_str());
					if (result != 0)
					{
						//return -1;
						failed = true;
					}
					break;
				}
			}
		//auto sourcetimestamp = std::filesystem::last_write_time(sourcefilelist[i]);
					
		}
	}

	if (failed.load())
	{
		return -1 ;
	}*/

	if (Compile() != 0)
	{
		return -1;
	}

	/*if (std::filesystem::exists(output))
	{
		auto exetimestamp = std::filesystem::last_write_time(output);

		for (int i = 0 ; i < ObjectFileList.size() ; i++) 
		{
			auto objtimestamp = std::filesystem::last_write_time(ObjectFileList[i]);

			if (objtimestamp > exetimestamp)
			{
				std::string command;
				if (!compiler.empty())
				{
					command = compiler + " ";
				}
				else
				{
					command = "clang++ ";
				}
				for (int i = 0 ; i < ObjectFileList.size() ; i++)
				{
					command += ObjectFileList[i] + " ";
				}
						
				command += "-o " + output;
				if (!flags.empty())
				{
					command += " " + flags;
				}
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
		std::string command;
		if (!compiler.empty())
		{
			command = compiler + " ";
		}
		else
		{
			command = "clang++ ";
		}

		for (int i = 0 ; i < ObjectFileList.size() ; i++)
		{
			command += ObjectFileList[i] + " " ;
		}

		command += "-o " + output;
		if (!flags.empty())
		{
			command += " " + flags;
		}
		int result = std::system(command.c_str());
		if (result == 0)
		{
			return 0;
		}
				
		return -1;	
	}*/

	if (Link() != 0)
	{
		return -1;
	}

	return 0;


}

int Slop::Clean()
{
	if (output == "")
	{
		GetSource();
	}

	for (const auto& entry : std::filesystem::recursive_directory_iterator(std::filesystem::current_path()))
	{
		if (entry.is_regular_file())
		{
			if (entry.path().extension() == ".d" || entry.path().extension() == ".o" || entry.path().filename() == output)
			{
				try
				{
					std::filesystem::remove(std::filesystem::relative(entry.path()).string());
				}
				catch (const std::filesystem::filesystem_error& e)
				{
					std::cerr << "Error: " << e.what() << "\n";
					return -1;
				}
			}
		}
	}
	
	return 0;
}

int Slop::Run()
{
	if (Build() != 0)
	{
		return -1;
	}
	std::string command = "./" + output;
	int result = std::system(command.c_str());
	return result;
}

void Slop::Version()
{
	std::cout << version << std::endl;
}
