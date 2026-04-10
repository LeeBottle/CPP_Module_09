#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(void)
{
	//std::cout << "BitcoinExchange Default Constructor called" << std::endl;
}

BitcoinExchange::~BitcoinExchange(void)
{
	//std::cout << "BitcoinExchange Destructor called" << std::endl;
}
BitcoinExchange::BitcoinExchange(const BitcoinExchange& other)
	: _coinData(other._coinData)
{
	//std::cout << "BitcoinExchange Copy Constructor called" << std::endl;
}
BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
	//std::cout << "BitcoinExchange Copy Assignment Operator called" << std::endl;
	if (this != &other)
	{
		this->_coinData = other._coinData;
	}
	return *this;
}

BitcoinExchange::BitcoinExchange(const std::string& dbFile)
{
	//std::cout << "BitcoinExchange Designated Constructor called" << std::endl;
	std::ifstream ifs(dbFile.c_str());
	if (!ifs.is_open())
	{
		std::cerr << "Error: could not open csv file: " << dbFile << std::endl;
		exit(1);
	}
	std::string line;
	if (!std::getline(ifs, line))
	{
		std::cerr << "Error: csv file is empty" << std::endl;
		exit(1);
	}

	while (std::getline(ifs, line))
	{
		if (line.empty())
			continue;
		size_t pos = line.find(',');
		if (pos != std::string::npos)
		{
			std::string date = line.substr(0, pos);
			std::string rateStr = line.substr(pos + 1);
			char* endptr;
			float rate = static_cast<float>(std::strtod(rateStr.c_str(), &endptr));
			if (*endptr != '\0')
				continue;
			_coinData[date] = rate;
		}
	}
	ifs.close();
}

bool BitcoinExchange::inputFileChecker(const std::string& filename)
{
	std::ifstream ifs(filename.c_str());
	if (!ifs.is_open())
	{
		std::cerr << "Error: could not open data file: " << filename << std::endl;
		return 1;
	}
	std::string line;
	if (!std::getline(ifs, line))
	{
		std::cerr << "Error: Data file is empty" << std::endl;
		return 1;
	}
	return 0;
}

bool BitcoinExchange::valueDateChecker(const std::string date)
{
	if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
		std::cerr << "Error: bad input => " << date << std::endl;
		return 1;
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (year < 2009 || (year == 2009 && month == 1 && day < 2))
	{
		std::cerr << "Error: Bitcoin has not been issued yet => " << date << std::endl;
		return 1;
	}

	if (month < 1 || month > 12)
	{
		std::cerr << "Error: bad input => " << date << std::endl;
		return 1;
	}

	int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
		daysInMonth[2] = 29;
	if (day < 1 || day > daysInMonth[month])
	{
		std::cerr << "Error: bad input => " << date << std::endl;
		return 1;
	}
	return 0;
}

bool BitcoinExchange::valueNumberChecker(double val)
{
	if (val < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return 1;
	}
	if (val > 1000)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return 1;
	}
	return 0;
}

void BitcoinExchange::compareValue(const std::string date, std::string num)
{
	if (valueDateChecker(date))
		return;
	if (num.empty())
	{
		std::cerr << "Error: empty value" << std::endl;
		return;
	}

	char* endptr;
	double val = std::strtod(num.c_str(), &endptr);
	if (*endptr != '\0')
	{
		std::cerr << "Error: bad input => " << num << std::endl;
		return;
	}
	if (valueNumberChecker(val))
		return;

	std::map<std::string, float>::iterator it = _coinData.upper_bound(date);
	if (it == _coinData.begin())
	{
		std::cerr << "Error: no valid date found in DB." << std::endl;
		return;
	}
	--it;

	std::cout << date << " => " << num << " = " << it->second * val << std::endl;
}

void BitcoinExchange::compare(const std::string& inputFile)
{
	if (inputFileChecker(inputFile))
		return;

	std::ifstream ifs(inputFile.c_str());
	std::string line;
	std::getline(ifs, line);

	while (std::getline(ifs, line))
	{
		if (line.empty()) continue;
		size_t pos = line.find('|');
		if (pos != std::string::npos)
		{
			std::string date = line.substr(0, pos);
			date.erase(std::remove(date.begin(), date.end(), ' '), date.end());
			std::string num = line.substr(pos + 1);
			num.erase(std::remove(num.begin(), num.end(), ' '), num.end());
			
			compareValue(date, num);
		}
		else
		{
			std::cerr << "Error: bad input => " << line << std::endl;
		}
	}
	ifs.close();
}