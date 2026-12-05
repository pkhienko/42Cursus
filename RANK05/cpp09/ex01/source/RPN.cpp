#include "RPN.hpp"
#include <iostream>
#include <limits>
#include <list>
#include <sstream>
#include <stack>
#include <stdexcept>

RPN::RPN( void ) {}

RPN::RPN( const RPN & ) {}

RPN	&RPN::operator=( const RPN & ) { return (*this); }

RPN::~RPN( void ) {}

long	RPN::calculate( long lhs, long rhs, char op ) const
{
	const long	maxVal = std::numeric_limits<long>::max();
	const long	minVal = std::numeric_limits<long>::min();

	switch (op)
	{
		case '+':
			if ((rhs > 0 && lhs > maxVal - rhs) || (rhs < 0 && lhs < minVal - rhs))
				throw std::runtime_error("Error");
			return (lhs + rhs);
		case '-':
			if ((rhs < 0 && lhs > maxVal + rhs) || (rhs > 0 && lhs < minVal + rhs))
				throw std::runtime_error("Error");
			return (lhs - rhs);
		case '*':
			if ((lhs > 0 && rhs > 0 && lhs > maxVal / rhs)
				|| (lhs > 0 && rhs < 0 && rhs < minVal / lhs)
				|| (lhs < 0 && rhs > 0 && lhs < minVal / rhs)
				|| (lhs < 0 && rhs < 0 && lhs < maxVal / rhs))
				throw std::runtime_error("Error");
			return (lhs * rhs);
		case '/':
			if (rhs == 0 || (lhs == minVal && rhs == -1))
				throw std::runtime_error("Error");
			return (lhs / rhs);
		default:
			throw std::runtime_error("Error");
	}
}

void	RPN::execute( const std::string &expression )
{
	std::stack<long, std::list<long> >	stack;
	std::istringstream	iss(expression);
	std::string			token;

	while (iss >> token)
	{
		if (token.size() != 1)
			throw std::runtime_error("Error");
		char	symbol = token[0];
		if (symbol >= '0' && symbol <= '9')
		{
			stack.push(symbol - '0');
			continue ;
		}
		if (stack.size() < 2)
			throw std::runtime_error("Error");
		long	rhs = stack.top();
		stack.pop();
		long	lhs = stack.top();
		stack.pop();
		stack.push(calculate(lhs, rhs, symbol));
	}
	if (stack.size() != 1)
		throw std::runtime_error("Error");
	std::cout << stack.top() << std::endl;
}
