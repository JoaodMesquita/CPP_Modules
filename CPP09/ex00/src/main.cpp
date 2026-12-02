#include "BitcoinExchange.hpp"

int	main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cout << "Run: " << av[0] << " <file>" << "\n";
		return 1;
	}

	try
	{
		BitcoinExchange btc;
		btc.validateInput(av[1]);
	}
	catch (std::exception &e)
	{
		std::cerr << e.what() << std::endl;
	}

	/* try
	{
		std::cout << "COPY CONSTRUCTOR" << std::endl;
		BitcoinExchange original;
		BitcoinExchange copy(original);
		
		std::cout << "ORIGINAL" << std::endl;
		std::cout << &original << std::endl;
		//original.validateInput(av[1]);

		std::cout << "----COPY----" << std::endl;
		std::cout << &copy << std::endl;
		copy.validateInput(av[1]);

	}
	catch (std::exception &e)
	{
		std::cerr << e.what() << std::endl;
	} */

	/* try
	{
		std::cout << "COPY ASSIGNEMENT" << std::endl;
		BitcoinExchange A;
		BitcoinExchange B;

		B = A;
		std::cout << &A << std::endl;
		std::cout << &B << std::endl;
		B.validateInput(av[1]);

	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	} */
	
	return 0;
}