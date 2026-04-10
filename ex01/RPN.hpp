#ifndef RPN_HPP
#define RPN_HPP
#include <iostream>
#include <stack>
#include <sstream>
#include <exception>

class RPN
{
public:
	RPN(void);
	RPN(const std::string& formula); 
	~RPN(void);
	RPN(const RPN& other);
	RPN& operator=(const RPN& other);
};

#endif