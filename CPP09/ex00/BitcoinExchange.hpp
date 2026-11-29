#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <map>

struct DATE
{
	int day;
	int month;
	int year;
};

class BitcoinExchange
{
	private:

		std::map<std::string, double> _database;
		int		checkFormat(const std::string &line, std::string &date, std::string &value);
		int	checkDate(const std::string &date);
		int checkValue(const std::string &value);
		void loadDataBase(const std::string &data_base);

	public:

		BitcoinExchange();
		//BitcoinExchange(const BitcoinExchange& other);
		//BitcoinExchange &operator=(const BitcoinExchange& other);
		~BitcoinExchange();

		void	validateInput(const std::string &input);
};

#endif