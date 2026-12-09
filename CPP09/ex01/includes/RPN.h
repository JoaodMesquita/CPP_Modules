#ifndef RPN_H
#define RPN_H

#include "iostream"
#include <stack>

class RPN
{
	private:
		std::stack<int>_elements;

	public:
		RPN();
		RPN(const RPN& other);
		RPN& operator=(const RPN& other);
		~RPN();

		std::stack<int> getElements();
		void result(const std::string& input);
};

#endif