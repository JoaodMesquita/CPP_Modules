#include "RPN.h"

int	main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cerr << "Error: Invalid number of arguments." << std::endl;
		return 1;
	}

	try
	{
		RPN test;
		test.result(av[1]);
		std::stack<int>container = test.getElements();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	
	return 0;
}