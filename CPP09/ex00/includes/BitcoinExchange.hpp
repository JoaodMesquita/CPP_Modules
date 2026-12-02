#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <map>

#define FILE_NOT_FOUND "Error: File not found."
#define INVALID_FILE "Error: Invalid File"
#define BAD_FORMAT "Error: Incorrect Format."
#define BAD_INPUT "Error: bad input."
#define INVALID_DATE "Error: Invalid date."
#define INVALID_EXCHANGE_RATE "Error: Invalid exchange rate."
#define DUPLICATE_DATE "Error: Duplicate date."
#define WRONG_DATE_FORMAT "Error: Wrong date format. Correct format: <YYYY-DD-MM>."
#define YEAR_ERROR "Error: year out of range."
#define MONTH_ERROR "Error: month out of range."
#define DAY_ERROR "Error: day out of range."
#define NOT_POSITIVE "Error: not a positive number."
#define TOO_LARGE "Error: too large a number."
#define NO_EARLIER_DATE "Error: No earlier date in database was found."

class BitcoinExchange
{
	private:

		std::map<std::string, double> _database;
		int		checkFormat(const std::string &line, std::string &date, std::string &value);
		int	checkDate(const std::string &date);
		int checkValue(const std::string &value);
		void loadDataBase(const std::string &data_base);
		double getExchangeRate(const std::string &date) const;

	public:

		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& other);
		BitcoinExchange &operator=(const BitcoinExchange& other);
		~BitcoinExchange();

		void	validateInput(const std::string &input);
		int		errorMessage(const std::string error);
};

#endif