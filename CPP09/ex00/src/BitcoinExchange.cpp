#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{
	loadDataBase("data.csv");
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : _database(other._database) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange& other)
{
	if(this != &other)
		_database = other._database;
	return *this;
}

BitcoinExchange::~BitcoinExchange(){}

void	BitcoinExchange::loadDataBase(const std::string &data_base)
{
	std::ifstream file(data_base.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: File not found.");

	std::string line;
	getline(file, line);
	if (line.empty() || line != "date,exchange_rate")
			throw std::runtime_error("Error: Invalid File");
	while(getline(file,line))
	{
		if (line.empty())
			continue;
		std::size_t pos = line.find(",");
		if (pos == std::string::npos)
			throw std::runtime_error("Error: Incorrect Format.");

		std::string date = line.substr(0, pos);
		if (!checkDate(date))
			throw std::runtime_error("Error: Invalid date.");

		std::string exchange_rate = line.substr(pos + 1);
		if (exchange_rate.empty() || exchange_rate.find_first_not_of(" \t") == std::string::npos)
			throw std::runtime_error("Error: Invalid exchange rate.");

		std::size_t first_char = exchange_rate.find_first_not_of(" \t");
		std::size_t last_char = exchange_rate.find_last_not_of(" \t");
		std::string exchange_rate_value = exchange_rate.substr(first_char, last_char - first_char + 1);
		
		char *end;
		double number = std::strtod(exchange_rate_value.c_str(), &end);
		if (end == exchange_rate_value.c_str() || *end != '\0' || number < 0)
			throw std::runtime_error("Error: Invalid exchange rate value.");
		
		if(!_database.insert(std::make_pair(date, number)).second)
			throw std::runtime_error("Error: Duplicate date.");
	}
}

void	BitcoinExchange::validateInput(const std::string &input)
{
	std::string date;
	std::string value;

	std::ifstream file(input.c_str());
	if (file.is_open())
	{
		std::string line;
		getline(file, line);
		if (line.empty() || line != "date | value")
			throw std::runtime_error("Error: Invalid File.");
		while(getline(file, line))
		{
			if (!checkFormat(line, date, value))
				continue;
			else if (!checkDate(date))
				continue;
			else if (!checkValue(value))
				continue;
			
			char *end;
			double exchange_rate = getExchangeRate(date);
			double result = (std::strtod(value.c_str(), &end)) * exchange_rate;
			std::cout << date << "=>" << value << " => " << result << std::endl;
		}	
	}
	else
		throw std::runtime_error("Error: File not found.");
}

int	BitcoinExchange::checkFormat(const std::string &line, std::string &date, std::string &value)
{
	std::size_t pos = line.find("|");
	if (pos == std::string::npos)
	{
		std::cerr << "Error: bad input." << "\n";
		return 0;
	}	
	date = line.substr(0, pos);
	value = line.substr(pos + 1);

	if (date.empty() || date.find_first_not_of(" \t") == std::string::npos)
	{
		std::cerr << "Error: bad input." << "\n";
		return 0;
	}
	else if (value.empty() || value.find_first_not_of(" \t") == std::string::npos)
	{
		std::cerr << "Error: bad input." << "\n";
		return 0;
	}
	else if (value.find("|") != std::string::npos)
	{
		std::cerr << "Error: bad input." << "\n";
		return 0;
	}
	return 1;
}

int	BitcoinExchange::checkDate(const std::string &date)
{
	std::size_t first_char = date.find_first_not_of(" \t");
	std::size_t last_char = date.find_last_not_of(" \t");
	std::string str = date.substr(first_char, last_char - first_char + 1);

	if (str.size() != 10 || (str[4] != '-' || str[7] != '-'))
	{
		std::cerr << "Error: Wrong date format => <YYYY-DD-MM>." << "\n";
		return 0;
	}
	for (std::size_t i = 0; i < str.size(); i++)
	{
		if (str[i] == '-')
			i++;
		else if (std::isdigit(static_cast<unsigned char>(str[i])) == 0)
		{
			std::cerr << "Error: Wrong date format => <YYYY-DD-MM>." << "\n";
			return 0;
		}
	}

	std::string year = str.substr(0, str.find("-"));
	std::string month = str.substr(str.find("-") + 1, str.find_last_of("-") - str.find("-") - 1);
	std::string day = str.substr(str.find_last_of("-") + 1);
	
	int number_of_days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
	int yearInt = atoi(year.c_str());
	int dayInt = atoi(day.c_str());
	int monthInt = atoi(month.c_str());

	if (yearInt <= 1800 || yearInt > 3000)
	{
		std::cerr << "Error: year out of range." << std::endl;
		return 0;
	}
	else if ((yearInt % 400 == 0) || (yearInt % 4 == 0 &&  yearInt % 100 != 0))
			number_of_days[2] = 29;
	else
		number_of_days[2] = 28;
	if (monthInt < 1 || monthInt > 12)
	{
		std::cerr << "Error: month out of range." << std::endl;
		return 0;
	}
	if (dayInt < 1 || dayInt > number_of_days[monthInt])
	{
		std::cerr << "Error: day out of range." << std::endl;
		return 0;
	}

	return 1;
}

int	BitcoinExchange::checkValue(const std::string &value)
{
	std::size_t first_char = value.find_first_not_of(" \t");
	std::size_t last_char = value.find_last_not_of(" \t");
	std::string value_str = value.substr(first_char, last_char - first_char + 1);
	
	char *end;
	double number = std::strtod(value_str.c_str(), &end);
	if (end == value_str.c_str() || *end != '\0')
	{
		std::cerr << "Error: bad input." << std::endl;
		return 0;
	}
	else if (number < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return 0;
	}
	else if (number > 1000)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return 0;
	}
	return 1;
}

double BitcoinExchange::getExchangeRate(const std::string &date) const
{
	std::map<std::string, double>::const_iterator it = _database.upper_bound(date);
	if (it == _database.begin())
		throw std::runtime_error("Error: No earlier date in database was found.");
	it--;
	return it->second;
}

//CRIAR FUNCAO EraseWhitespaces
//criar header para mensagens de erro