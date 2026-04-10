#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>

class BitcoinExchange
{
private:
	std::map<std::string, float> _coinData;

public:
	BitcoinExchange(void);
	BitcoinExchange(const std::string& dbFile); 
	~BitcoinExchange(void);
	BitcoinExchange(const BitcoinExchange& other);
	BitcoinExchange& operator=(const BitcoinExchange& other);

	void compareValue(const std::string date, std::string num);
	void compare(const std::string& inputFile);
	
	bool inputFileChecker(const std::string& filename);
	bool valueDateChecker(const std::string date);
	bool valueNumberChecker(double val);
};

#endif