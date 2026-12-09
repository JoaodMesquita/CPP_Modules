#include "RPN.h"
#include <cstring>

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
	return (c == '+' || c == '-' || c == '*' || c == '/');
}

std::stack<int> RPN::getElements()
{
	return _elements;
}
//error if empty or spaces
//error in divison by 0
//result must end with only 1 value in the stack
void RPN::result(const std::string& input)
{
	for (std::size_t i = 0; i < input.size(); i++)
	{
		if (input[i] == ' ')
			continue;
		if(std::isdigit(static_cast<unsigned char>(input[i])) 
			&& !std::isdigit(static_cast<unsigned char>(input[i + 1])))
		{
				int number = input[i] - '0';
				_elements.push(number);
		}
		else if(is_operator(input[i]))
		{
			int number2 = _elements.top();
			_elements.pop();
			int number1 = _elements.top();
			_elements.pop();
			switch(input[i])
			{
				case '+':
					_elements.push(number1 + number2);
					break;
				case '-':
					_elements.push(number1 - number2);
					break;
				case '*':
					_elements.push(number1 * number2);
					break;
				case '/':
					_elements.push(number1 / number2);
					break;
			}
		}
		else
			throw std::runtime_error("Error");
	}
	std::cout << _elements.top() << std::endl;
}
