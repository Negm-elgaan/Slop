#include "Slop.h"

std::vector<std::string> Slop::splitstring(std::string line)
{
while (!line.empty() && std::isspace(static_cast<unsigned char>(line.front())))
{
line.erase(0,1);
}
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

void Slop::GetSource()
{
	ListVec.clear();
	
	sourcefilelist.clear();
	ObjectFileList.clear();
	//DepList.clear();
	if (configfile == "")
	{
		List mylist;
		for (const auto& entry : std::filesystem::recursive_directory_iterator(std::filesystem::current_path()))
		{
			if (entry.is_regular_file())
			{
				if (entry.path().extension() == ".cpp")
				{
					mylist.sourcefilelist.push_back(std::filesystem::relative(entry.path()).string());
				}
			}
		}
		mylist.output = std::filesystem::current_path().filename().string();
		ListVec.push_back(mylist);
		return ;
	}
	std::ifstream file(configfile);
	std::string line;
	std::string smallline;
	if (file.is_open())
	{
		std::stringstream buffer;
		buffer << file.rdbuf();
		line = buffer.str();
	}
	while (true)
	{
		List mylist;
		size_t newpos = line.find("#");
		if (newpos == std::string::npos)
		{
			mylist.output = line.substr(line.find("output=") + 7);
			mylist.output = mylist.output.substr(0 , mylist.output.find("\n"));
			size_t pos = line.find("flags=");
			if (pos != std::string::npos)
			{
				mylist.flags = line.substr(pos + 6);
			mylist.flags = mylist.flags.substr(0 , mylist.flags.find("\n"));
			}
			pos = line.find("compiler_flags=");
			if (pos != std::string::npos)
			{
				mylist.compiler_flags = line.substr(pos + 15);
			mylist.compiler_flags = mylist.compiler_flags.substr(0 , mylist.compiler_flags.find("\n"));
			}
			pos = line.find("linker_flags=");
			if (pos != std::string::npos)
			{
				mylist.linker_flags = line.substr(pos + 13);
			mylist.linker_flags = mylist.linker_flags.substr(0 , mylist.linker_flags.find("\n"));
			}
			pos = line.find("compiler=");
			if (pos != std::string::npos)
			{
				mylist.compiler = line.substr(pos + 9);
				mylist.compiler = mylist.compiler.substr(0 , mylist.compiler.find("\n"));
			}
   pos = line.find("build_command=");
   if (pos != std::string::npos)
			{
				mylist.build_command = line.substr(pos + 14);
   mylist.build_command = mylist.build_command.substr(0 , mylist.build_command.find("\n"));
   }
pos = line.find("depends=");
  if (pos != std::string::npos)
   {
      std::string special_line = line.substr(pos + 8 , line.find("\n") - (pos + 8));
mylist.Dependencies = splitstring(special_line);
}
pos = line.find("extensions=");
  if (pos != std::string::npos)
   {
      std::string special_line = line.substr(pos + 11 , line.find("source=") - (pos + 11));
mylist.Extensions = splitstring(special_line);
}
			line  = line.substr(0 , line.find("output=") - 1);
			line = line.substr(line.find("source=") + 7);
			mylist.sourcefilelist = splitstring(line);
			ListVec.push_back(mylist);
			break;
		}
		smallline = line.substr(0 , newpos);
		mylist.output = smallline.substr(smallline.find("output=") + 7);
		mylist.output = mylist.output.substr(0 , mylist.output.find("\n"));
		size_t pos = smallline.find("flags=");
		if (pos != std::string::npos)
		{
			mylist.flags = smallline.substr(pos + 6);
			mylist.flags = mylist.flags.substr(0 , mylist.flags.find("\n"));
		}
		pos = smallline.find("compiler_flags=");
		if (pos != std::string::npos)
		{
			mylist.compiler_flags = smallline.substr(pos + 15);
			mylist.compiler_flags = mylist.compiler_flags.substr(0 , mylist.compiler_flags.find("\n"));
		}
		pos = smallline.find("linker_flags=");
		if (pos != std::string::npos)
		{
			mylist.linker_flags = smallline.substr(pos + 13);
			mylist.linker_flags = mylist.linker_flags.substr(0 , mylist.linker_flags.find("\n"));
		}
		pos = smallline.find("compiler=");
		if (pos != std::string::npos)
		{
			mylist.compiler = smallline.substr(pos + 9);
			mylist.compiler = mylist.compiler.substr(0 , mylist.compiler.find("\n"));
		}
  pos = smallline.find("build_command=");
 if (pos != std::string::npos)
			{
				mylist.build_command = smallline.substr(pos + 14);
   mylist.build_command = mylist.build_command.substr(0 , mylist.build_command.find("\n"));
   }
pos = smallline.find("depends=");
  if (pos != std::string::npos)
   {
      std::string special_line = smallline.substr(pos + 8 , smallline.find("\n") - (pos + 8));
mylist.Dependencies = splitstring(special_line);
}
pos = smallline.find("extensions=");
  if (pos != std::string::npos)
   {
      std::string special_line = smallline.substr(pos + 11 , smallline.find("source=") - (pos + 11));
mylist.Extensions = splitstring(special_line);
}
		smallline  = smallline.substr(0 , smallline.find("output=") - 1);
		smallline = smallline.substr(smallline.find("source=") + 7);
		mylist.sourcefilelist = splitstring(smallline);
		ListVec.push_back(mylist);
		line = line.substr(newpos + 1);
		line = line.substr(line.find("\n"));
	}
	for (int i = 0 ; i < ListVec.size() ; i++)
	{
		if (ListVec[i].output[ListVec[i].output.size() - 2] == '.' && ListVec[i].output[ListVec[i].output.size() - 1] == 'a')
		{
			ListVec[i].is_static_lib = true;
		}
	}
}

std::vector <std::string> Slop::GetObject(std::vector <std::string> source , std::vector <std::string> extensions)
{
	std::vector <std::string> Object;
	Object.resize(source.size());

	if (extensions.empty())
	{
		for (int i = 0 ; i < source.size() ; i++)
		{
			Object[i] = source[i];
			//Object[i].replace(Object[i].find(".cpp") + 1 , 3 ,"o");
std::filesystem::path file_path(Object[i]);
file_path.replace_extension(".o");
Object[i] = file_path.string();
		}
	}

	else
	{
		for (int i = 0 ; i < source.size() ; i++)
		{
			Object[i] = source[i];
			std::filesystem::path p(Object[i]);
			for (int j = 0 ; j < extensions.size() ; j++)
			{
				if (extensions[j] == p.extension().string())
				{		
					Object[i].replace(Object[i].find(p.extension().string()), 1  ,"_"); // replaces . with _
					Object[i] += ".o"; // then adds .o so main.c becomes main_c.o and main.cpp becomes main_cpp.o prevents colloisons!
					break;
				}
			}
			
		}
	}
	
	return Object;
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
while (pos != std::string::npos && pos + 1 < line.size())
{
 if (line[pos + 1] == '\\' || line[pos + 1] == '\/')
 {
     pos = line.find(":" , pos + 1);
  }
else 
{
 break;
}
}
if (pos == std::string::npos)
	{
		return {};
	}
	line = line.substr(pos + 2);
	
	pos = 0;

	while ((pos = line.find("\\\r\n" , pos)) != std::string::npos)
	{
		line.replace(pos , 3 , " ");
		pos += 1;
	}

	pos = 0;

	while ((pos = line.find("\\\n" , pos)) != std::string::npos)
	{
		line.replace(pos , 2 , " ");
		pos += 1;
	}

	std::replace_if(line.begin() , line.end() , [](unsigned char c) { return std::isspace(c); }  , ' ');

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
	dep_graph = nullptr;
}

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
		dep_graph = nullptr;
}

std::vector <std::string> Slop::CheckDir(std::vector <std::string> source , std::vector <std::string> extensions)
{
	std::vector <std::string> Expanded;
	if (extensions.empty())
	{
	for (int i = 0 ; i < source.size(); i++)
	{
		std::filesystem::path my_path(source[i]);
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
			Expanded.push_back(source[i]);
		}
	}
	}
	else
	{
		for (int i = 0 ; i < source.size(); i++)
		{
			std::filesystem::path my_path(source[i]);
			if (std::filesystem::is_directory(my_path))
			{
				for (const auto& entry : std::filesystem::recursive_directory_iterator(my_path))
				{
					if (entry.is_regular_file())
					{
						for (std::string ext : extensions)
						{
							if (entry.path().extension() == ext)
							{
								Expanded.push_back(std::filesystem::relative(entry.path()).string());
								break;
							}
						}
					}
				}
			}
			else
			{
				Expanded.push_back(source[i]);
			}
		}
	}
	
	source = Expanded;
	checkcalled = true;
	return source;
}

int Slop::Compile()
{
	GetSource();

	/*if (!dep_graph)
	{
		dep_graph = new clsGraph <std::string> (ListVec.size());
	}

	for (List& list : ListVec)
	{
		dep_graph->InsertNode(list.output);
	}

	for (List& list : ListVec)
	{
		int index1 = dep_graph->GetIndex(list.output);
		for (std::string& dep : list.Dependencies)
		{
			int index2 = dep_graph->GetIndex(dep);
			if (index2 != -1)
			{
				dep_graph->InsertEdge(index2 , index1);
			}
			else
			{
				std::filesystem::path dep_file_path = dep;
				if (!std::filesystem::exists(dep_file_path))
				{
					std::cout << "Error cannot find dependency file \"" << dep << "\" !\n";
					//delete dep_graph;
					//dep_graph = nullptr;
					return -1;
				}
			}
		}
	}

	indices = dep_graph->Kahn();*/

	if (BuildDepGraph() != 0)
	{
		return -1;
	}

	/*for (List& list : ListVec)*/
	for (int& index : indices)
	{
		//#define list ListVec[index] 
		List& list = ListVec[index];
		//size_t expected = list.ObjectFileList.size();
  if (!list.build_command.empty())
  {
      int r = std::system(list.build_command.c_str());
      if (r != 0)
      {
          std::cout << "compile failed!\n";
		//delete dep_graph;
					//dep_graph = nullptr;
          return -1;
      }
   
      continue;
  }
		list.sourcefilelist = CheckDir(list.sourcefilelist , list.Extensions);
		list.ObjectFileList = GetObject(list.sourcefilelist , list.Extensions);
		std::string compile;
		if (!list.compiler.empty())
		{
			compile = list.compiler + " -MMD -MP -c ";	
		}
		else
		{
			compile = "clang++ -MMD -MP -c ";
		}
		std::atomic<bool> failed(false);
		std::atomic<bool> object_changed(false);
		#pragma omp parallel for schedule(dynamic)
		for (int i = 0 ; i < list.sourcefilelist.size(); i++)
		{
			if (failed.load())
			{
    				continue;
			}
			std::string command;
			if (!std::filesystem::exists(list.ObjectFileList[i]))
			{
				if (!list.compiler_flags.empty())
				{
					command = compile + list.compiler_flags + " " + list.sourcefilelist[i] + " -o " + list.ObjectFileList[i];
				}
				else
				{
					command = compile + list.sourcefilelist[i] + " -o " + list.ObjectFileList[i];
				}
				int result = std::system(command.c_str());
				if (result != 0)
				{
					//return -1;
					failed = true;
				}
				object_changed = true;
			
			}
				
			else
			{
				auto sourcetimestamp = std::filesystem::last_write_time(list.sourcefilelist[i]);
				auto objtimestamp = std::filesystem::last_write_time(list.ObjectFileList[i]);
				//std::string depfilename = list.sourcefilelist[i];
std::string depfilename = list.ObjectFileList[i];
			/*	if (depfilename.find(".cpp") != std::string::npos)
				{
					depfilename.replace(depfilename.find(".cpp") + 1 , 3 ,"d");
				}
				else if (depfilename.find(".c") != std::string::npos)
				{
					depfilename.replace(depfilename.find(".c") + 1 , 1 , "d");
				}*/
				//DepList = GetDep(depfilename);
if (depfilename.rfind(".o") != std::string::npos)
				{
depfilename.replace(depfilename.rfind(".o") + 1 , 1 ,"d");
}
				std::vector<std::string> DepList = GetDep(depfilename);
				if (DepList.empty())
				{
					if (!list.compiler_flags.empty())
					{
						command = compile +list.compiler_flags + " " + list.sourcefilelist[i] + " -o " + list.ObjectFileList[i];
					}
					else
					{
						command = compile + list.sourcefilelist[i] + " -o " + list.ObjectFileList[i];
					}
					int result = std::system(command.c_str());
					if (result != 0)
					{
						//return -1;
						failed = true;
					}
					else
					{
						object_changed = true;
					}
continue;
				}
				if (sourcetimestamp > objtimestamp)
				{
					if (!list.compiler_flags.empty())
					{
						command = compile +list.compiler_flags + " " + list.sourcefilelist[i] + " -o " + list.ObjectFileList[i];
					}
					else
					{
						command = compile + list.sourcefilelist[i] + " -o " + list.ObjectFileList[i];
					}
					int result = std::system(command.c_str());
					if (result != 0)
					{
						//return -1;
						failed = true;
					}
					/*if (list.is_static_lib)
					{
						command = "ar rcs " +  list.output + " " + list.sourcefilelist[i];
						int result = std::system(command.c_str());
						if (result != 0)
						{
							//return -1;
							failed = true;
						}
					}*/
					object_changed = true;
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
						if (!list.compiler_flags.empty())
						{
							command = compile + list.compiler_flags + " " + list.sourcefilelist[i] + " -o " + list.ObjectFileList[i];
						}
						else
						{
							command = compile + list.sourcefilelist[i] + " -o " + list.ObjectFileList[i];
						}
						int result = std::system(command.c_str());
						if (result != 0)
						{
							//return -1;
							failed = true;
						}
						/*if (list.is_static_lib)
						{
							command = "ar rcs " +  list.output + " " + list.sourcefilelist[i];
							int result = std::system(command.c_str());
							if (result != 0)
							{
							//return -1;
							failed = true;
							}
						}*/
						object_changed = true;
						break;
					}
				}
			//auto sourcetimestamp = std::filesystem::last_write_time(sourcefilelist[i]);
					
			}
		}

				
		if (failed.load())
		{
			//delete dep_graph;
			//dep_graph = nullptr;
			return -1 ;
		}
		
		//size_t actual = list.ObjectFileList.size();
		if (list.is_static_lib && (object_changed  || !std::filesystem::exists(list.output)))
				{
					std::string archive_command;
					archive_command = "ar rcs " +  list.output + " ";
					for (std::string& s : list.ObjectFileList)
					{
						archive_command += s + " ";
					}
					int result = std::system(archive_command.c_str());
					if (result != 0)
					{
						//delete dep_graph;
						//dep_graph = nullptr;
						return -1;
					}
					object_changed = false;
				}

		}
	
		//#undef list
		//delete dep_graph;
		//dep_graph = nullptr;
		return 0;
	}

int Slop::Link()
{
	if (ListVec.empty())
	{
		GetSource();
	}
	

	if (indices.empty())
	{	
		if (BuildDepGraph() != 0)
		{
			return -1;
		}	
	}

	if (!checkcalled)
	{
		/*for (List& list : ListVec)*/
		for (int& index : indices)
		{
		List& list = ListVec[index];
   if (!list.build_command.empty())
   {
       continue;
   }
			list.sourcefilelist = CheckDir(list.sourcefilelist , list.Extensions);
		}
	}
	for (List& list : ListVec)
	{
  if (!list.build_command.empty())
   {
       continue;
   }
		if (list.ObjectFileList.empty())
		{
			list.ObjectFileList = GetObject(list.sourcefilelist , list.Extensions);
		}
	}
	/*for (List& list : ListVec)*/
		for (int& index : indices)
		{
		List& list = ListVec[index];
  if (!list.build_command.empty())
   {
       continue;
   }
		bool link = false;
		if (!list.is_static_lib)
		{

		if (std::filesystem::exists(list.output))
		{
			auto exetimestamp = std::filesystem::last_write_time(list.output);
			std::string command;
			for (int i = 0 ; i < list.ObjectFileList.size() ; i++) 
			{
				auto objtimestamp = std::filesystem::last_write_time(list.ObjectFileList[i]);

				if (objtimestamp > exetimestamp)
				{
					link = true;
					break;	
				}

			}

			for (int i = 0 ; i < list.Dependencies.size() ; i++)
			{
				auto deptimestamp = std::filesystem::last_write_time(list.Dependencies[i]);

				if (deptimestamp > exetimestamp)
				{
					link = true;
					break;
				}
			}

			//return 0;
					if (link)
					{
					if (!list.compiler.empty())
					{
						command = list.compiler + " ";
					}
					else
					{
						command = "clang++ ";
					}
					for (int i = 0 ; i < list.ObjectFileList.size() ; i++)
					{
						command += list.ObjectFileList[i] + " ";
					}
					command += "-o " + list.output;
					/*if (!list.flags.empty())
					{
						command += " " + list.flags;
					}*/
					if (!list.linker_flags.empty())
					{
						command += " " + list.linker_flags;
					}
					int result = std::system(command.c_str());
					if (result != 0)
					{
						return -1;
					}
					}
		}

		else
		{
			std::string command;
			if (!list.compiler.empty())
			{
				command = list.compiler + " ";
			}
			else
			{
				command = "clang++ ";
			}

			for (int i = 0 ; i < list.ObjectFileList.size() ; i++)
			{
				command += list.ObjectFileList[i] + " " ;
			}
	
			command += "-o " + list.output;
			/*if (!list.flags.empty())
					{
						command += " " + list.flags;
					}*/
					if (!list.linker_flags.empty())
					{
						command += " " + list.linker_flags;
					}
			int result = std::system(command.c_str());
			if (result != 0)
			{
				return -1;
			}
				
			//return -1;	
		}
		}
	}
	return 0;
}

int Slop::Build()
{

	if (Compile() != 0)
	{
		return -1;
	}

	if (Link() != 0)
	{
		return -1;
	}

	return 0;


}

int Slop::Clean(std::string what)
{
	if (ListVec.empty())
	{
		GetSource();
	}
	
		/*if (output == "")
		{
			GetSource();
		}*/

		if (what.empty())
		{
			for (const auto& entry : std::filesystem::recursive_directory_iterator(std::filesystem::current_path()))
			{
				if (entry.is_regular_file())
				{
					if (entry.path().extension() == ".d" || entry.path().extension() == ".o")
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
			for (List& list : ListVec)
			{
				std::filesystem::remove(list.output);
			}
	}
	
	else if (what == "dep")
	{
		for (const auto& entry : std::filesystem::recursive_directory_iterator(std::filesystem::current_path()))
			{
				if (entry.is_regular_file())
				{
					if (entry.path().extension() == ".d")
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
	}

	else if (what == "obj")
	{
		for (const auto& entry : std::filesystem::recursive_directory_iterator(std::filesystem::current_path()))
			{
				if (entry.is_regular_file())
				{
					if (entry.path().extension() == ".o")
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
	}
	
	else
	{
		for (List& list : ListVec)
		{
			std::filesystem::remove(list.output);
		}
	}
	return 0;
}

int Slop::Run()
{
	char T;
	if (Build() != 0)
	{
		return -1;
	}
	for (List& list : ListVec)
	{
		if (!list.is_static_lib)
		{			

#if defined(_WIN32) || defined(_WIN64)
   std::string command = list.output;
   int result = std::system(command.c_str());
			if (result != 0)
			{
				return -1;
			}
#else
			std::string command = "./" + list.output;
			int result = std::system(command.c_str());
			if (result != 0)
			{
				return -1;
			}
 #endif
		}
	}
	
	return 0;
}

void Slop::Set_Config(std::string filename)
{
	configfile = filename;
	compiler = "";
	flags = "";
	checkcalled = false;
}

int Slop::BuildDepGraph() // void for now but will detect cycle later
{
                dep_graph = new clsGraph <std::string> (ListVec.size());
        

        for (List& list : ListVec)
        {
                dep_graph->InsertNode(list.output);
        }

        for (List& list : ListVec)
        {
                int index1 = dep_graph->GetIndex(list.output);
                for (std::string& dep : list.Dependencies)
                {
                        int index2 = dep_graph->GetIndex(dep);
                        if (index2 != -1)
                        {
                                dep_graph->InsertEdge(index2 , index1);
                        }
                        else
                        {
                                std::filesystem::path dep_file_path = dep;
                                if (!std::filesystem::exists(dep_file_path))
                                {
                                        std::cout << "Error cannot find dependency file \"" << dep << "\" !\n";
                                        delete dep_graph;
                                        dep_graph = nullptr;
                                        return -1;
                                }
                        }
                }
        }

        indices = dep_graph->Kahn();
        delete dep_graph;
        dep_graph = nullptr;
        return 0;
}

int Slop::Upgrade()
{
	/*const char* command = "git ls-remote https://github.com/Negm-elgaan/Slop.git refs/heads/Multi_Target";
	FILE* piper = popen(command , "r");
	
	if (!piper)
	{
		return -1;
	}

	char Buf[256];
	std::string Output;
	while (fgets(Buf , sizeof(Buf) , piper))
	{
		Output += Buf;
	}

	pclose(piper);

	Output = Output.substr(0,40);	

	if (BUILD_SHA != Output)
	{
		int result = std::system("git clone --branch Multi_Target https://github.com/Negm-elgaan/Slop.git /tmp/Slop");

		if (result != 0)
		{
			return -1;
		}

		char Buf[PATH_MAX];

		if (getcwd(Buf , sizeof(Buf)) == nullptr)
		{
			return -1;
		}

		std::string Origin_Dir = Buf;

		if (chdir("/tmp/Slop") != 0)
		{
			return -1;
		}

		result = std::system("printf '#pragma once\\n#include <string>\\ninline const std::string BUILD_SHA = \"'$(git rev-parse HEAD)'\";\\n' > version.h");

		if (result != 0)
		{
			return -1;
		}
		
		result = std::system("Slop");
		
		if (result != 0)
		{
			return -1;
		}

		result = std::system("cp -f /tmp/Slop/Slop /usr/local/bin/Slop.new");

		if (result != 0)
		{
			return -1;
		}		
		
		result = std::system("mv -f /usr/local/bin/Slop.new /usr/local/bin/Slop");
		
		if (result != 0)
		{
			return -1;
		}

		result = std::system("chmod +x /usr/local/bin/Slop");
		
		if (result != 0)
		{
			return -1;
		}

		result = std::system("rm -r /tmp/Slop");

		if (result != 0)
		{
			return -1;
		}
		
		if (chdir(Origin_Dir.c_str()) != 0)
		{
			return -1;
		}
		
		return 1; //update happened
	}
	
	return 0; //no updates found*/

	const char* command = "curl -s --connect-timeout 15 --max-time 0 --speed-time 20 --speed-limit 1 http://41.37.112.94:8888/version";
	FILE* piper = popen(command , "r");
	
	if (!piper)
	{
		return -1;
	}

	char Buf[256];
	std::string Output;
	while (fgets(Buf , sizeof(Buf) , piper))
	{
		Output += Buf;
	}

	pclose(piper);

	Output = Output.substr(0,40);	

	if (BUILD_SHA != Output)
	{
		int result = std::system("cp -f /usr/local/bin/Slop /usr/local/bin/Old_Slop"); // copy first before overwriting if copy fails return so old slop isn't deleted

		if (result != 0)
		{
			return -1;
		}

		result = std::system("curl -sLo /tmp/Slop http://41.37.112.94:8888/release");

		if (result != 0)
		{
			return -1;
		}

		result = std::system("chmod +x /tmp/Slop");
 	
		if (result != 0)
		{
			return -1;
		}

		
		result = std::system("mv -f /tmp/Slop /usr/local/bin/Slop");
		
		if (result != 0)
		{
			return -1;
		}
		
		return 1;
	}
	
	return 0; //no updates found
}

void Slop::Version()
{
	std::cout << version << std::endl;
}
