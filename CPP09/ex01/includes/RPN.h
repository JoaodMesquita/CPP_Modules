#ifndef RPN_H
#define RPN_H

#include "iostream"


class RPN
{
	public:
		RPN();
		RPN(const RPN& other);
		RPN& operator=(const RPN& other);
		~RPN();

		void result(const std::string& input);
};

#endif