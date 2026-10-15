#ifndef NODE_HPP
#define NODE_HPP

#include <filesystem>

struct Node
{
	std::string name;
	std::string path;
	bool exist;
	std::filesystem::file_time_type last_write_time;
};

#endif
