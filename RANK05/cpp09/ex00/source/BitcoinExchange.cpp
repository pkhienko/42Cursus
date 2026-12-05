#include "BitcoinExchange.hpp"
#include <cerrno>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>

BitcoinExchange::BitcoinExchange( void ) { readData(); }

BitcoinExchange::BitcoinExchange( const BitcoinExchange &other ) : _data(other._data) {}

BitcoinExchange	&BitcoinExchange::operator=( const BitcoinExchange &other )
{
	if (this != &other)
		this->_data = other._data;
	return (*this);
}

BitcoinExchange::~BitcoinExchange( void ) {}

void	BitcoinExchange::readData( void )
{
	std::ifstream	file("data.csv");
	if (!file.is_open())
		file.open("data/data.csv");
	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	std::string	line;
	if (!std::getline(file, line))
		throw std::runtime_error("Error: empty database.");
	if (line != "date,exchange_rate")
		throw std::runtime_error("Error: invalid database header.");

	while (std::getline(file, line))
	{
		size_t	commaPos = line.find(',');
		if (commaPos == std::string::npos)
			continue ;
		std::string	date = line.substr(0, commaPos);
		std::string	rateStr = line.substr(commaPos + 1);
		if (!isValidDate(date))
			continue ;
		errno = 0;
		char	*end = NULL;
		double	rate = std::strtod(rateStr.c_str(), &end);
		if (errno == ERANGE || end == rateStr.c_str() || *end != '\0' || rate < 0)
			continue ;
		_data[date] = rate;
	}
	if (_data.empty())
		throw std::runtime_error("Error: empty database.");
}

bool	BitcoinExchange::isValidDate( const std::string &date ) const
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return (false);
	for (size_t i = 0; i < 10; i++)
	{
		if (i == 4 || i == 7)
			continue ;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return (false);
	}

	int	year = std::atoi(date.substr(0, 4).c_str());
	int	month = std::atoi(date.substr(5, 2).c_str());
	int	day = std::atoi(date.substr(8, 2).c_str());

	if (year < 1 || month < 1 || month > 12 || day < 1 || day > 31)
		return (false);
	if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
		return (false);
	if (month == 2)
	{
		bool	isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
		if (day > (isLeap ? 29 : 28))
			return (false);
	}
	return (true);
}

double	BitcoinExchange::parseValue( const std::string &line, const std::string &valueStr ) const
{
	size_t	firstDigitOrDot = 0;
	if (!valueStr.empty() && (valueStr[0] == '+' || valueStr[0] == '-'))
		firstDigitOrDot = 1;
	if (valueStr.find_first_not_of("0123456789.", firstDigitOrDot) != std::string::npos)
		throw std::runtime_error("Error: bad input => " + line);

	errno = 0;
	const char	*start = valueStr.c_str();
	char		*end = NULL;
	double		value = std::strtod(start, &end);
	if (end == start || *end != '\0')
		throw std::runtime_error("Error: bad input => " + line);
	if (value < 0)
		throw std::runtime_error("Error: not a positive number.");
	if (errno == ERANGE || value > 1000.0)
		throw std::runtime_error("Error: too large a number.");
	return (value);
}

void	BitcoinExchange::calculateValue( const std::string &date, double value ) const
{
	std::map<std::string, double>::const_iterator	iter = _data.upper_bound(date);
	if (iter == _data.begin())
		throw std::runtime_error("Error: date is too early => " + date);
	--iter;
	std::cout << date << " => " << value << " = " << (value * iter->second) << std::endl;
}

void	BitcoinExchange::executeLine( const std::string &line )
{
	if (line.empty())
		return ;

	size_t	sep = line.find(" | ");
	if (sep == std::string::npos)
		throw std::runtime_error("Error: bad input => " + line);

	std::string	date = line.substr(0, sep);
	if (!isValidDate(date))
		throw std::runtime_error("Error: bad input => " + line);
	calculateValue(date, parseValue(line, line.substr(sep + 3)));
}

void	BitcoinExchange::run( const std::string &filename )
{
	std::ifstream	file(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	std::string	line;
	if (!std::getline(file, line))
	{
		if (file.bad())
			throw std::runtime_error("Error: could not open file.");
		return ;
	}
	if (line != "date | value")
		throw std::runtime_error("Error: invalid input header.");
	while (std::getline(file, line))
	{
		try { executeLine(line); }
		catch (const std::exception &e) { std::cerr << e.what() << std::endl; }
	}
}
