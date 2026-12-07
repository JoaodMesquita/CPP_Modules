#include "RPN.h"

RPN::RPN(){}

//RPN::RPN(const RPN& other) {}

/* RPN &RPN::operator=(const RPN& other)
{
	if (this != &other)

	return this;
} */

RPN::~RPN(){}

int is_operator(char c)
{
	return (c == '+' || c == '-' || c == '*' || c == '/' || c == ' ');
}

void RPN::result(const std::string& input)
{
	for (std::size_t i = 0; i < input.size(); i++)
	{
		if(!std::isdigit(static_cast<unsigned char>(input[i])) && !is_operator(input[i]))
			throw std::runtime_error("Error: Program only accepts digits or operators");
	}
}