#ifndef EDGE_HPP
#define EDGE_HPP

#include <vector>
#include "Node.hpp"

struct Edge
{
	std::vector <Node*> VNodes;
	Node* output_node;
	std::string compiler;
	std::string flags;
	std::string compiler_flags;
	std::string linker_flags;
	std::string platform;
	std::string build_command;
	std::string output;
};

#endif
