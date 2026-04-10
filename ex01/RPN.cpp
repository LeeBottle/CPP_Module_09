#include "RPN.hpp"

RPN::RPN(void)
{
	//std::cout << "RPN Default Constructor called" << std::endl;
}
RPN::~RPN(void)
{
	//std::cout << "RPN Destructor called" << std::endl;
}
RPN::RPN(const RPN& other)
{
	//std::cout << "RPN Copy Assignment Operator called" << std::endl;
	(void)other;
}
RPN& RPN::operator=(const RPN& other)
{
	//std::cout << "RPN Designated Constructor called" << std::endl;
	(void)other;
	return *this;
}

RPN::RPN(const std::string& formula)
{
	std::stack<double> s;

	for (std::size_t i = 0; i < formula.length(); ++i)
	{
		char ch = formula[i];

		if (std::isspace(static_cast<unsigned char>(ch)))
			continue;

		if (std::isdigit(ch))
		{
			s.push(ch - '0');
		}
		else if (ch == '+' || ch == '-' || ch == '*' || ch == '/')
		{
			if (s.size() < 2)
			{
				std::cerr << "Error" << std::endl;
				return;
			}
			double n2 = s.top();
			s.pop();
			double n1 = s.top();
			s.pop();

			if (ch == '+')
				s.push(n1 + n2);
			else if (ch == '-')
				s.push(n1 - n2);
			else if (ch == '*')
				s.push(n1 * n2);
			else if (ch == '/')
			{
				if (n2 == 0)
				{
					throw std::runtime_error("Error");
				}
				s.push(n1 / n2);
			}
		}
		else
		{
			throw std::runtime_error("Error");
		}
	}

	if (s.size() != 1)
	{
		throw std::runtime_error("Error");
	}
	else
	{
		std::cout << s.top() << std::endl;
	}
}