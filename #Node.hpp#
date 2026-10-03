#ifndef NODE_HPP
#define NODE_HPP

struct Node
{
	std::string name;
	std::string compiler;
	std::string flags;
	std::string compiler_flags;
	std::string linker_flags;
	std::string platform;
	std::vector<std::string> sourcefilelist;
	std::vector<std::string> ObjectFileList;
	std::string build_command;
	std::string output;
        Node* prev;
	Node** dependencies;
	size_t dep_size;
};

#endif
