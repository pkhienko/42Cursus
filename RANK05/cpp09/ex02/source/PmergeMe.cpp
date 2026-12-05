#include "PmergeMe.hpp"

PmergeMe::Node::Node( int v, size_t i ) : val(v), idx(i) {}

PmergeMe::PmergeMe( void ) : _vector(), _deque(), _vectorTime(0.0), _dequeTime(0.0) {}

PmergeMe::PmergeMe( const PmergeMe &other )
	: _vector(other._vector), _deque(other._deque), _vectorTime(other._vectorTime), _dequeTime(other._dequeTime) {}

PmergeMe	&PmergeMe::operator=( const PmergeMe &other )
{
	if (this != &other)
	{
		this->_vector = other._vector;
		this->_deque = other._deque;
		this->_vectorTime = other._vectorTime;
		this->_dequeTime = other._dequeTime;
	}
	return (*this);
}

PmergeMe::~PmergeMe( void ) {}

double	PmergeMe::getVectorTime( void ) const { return (this->_vectorTime); }

double	PmergeMe::getDequeTime( void ) const { return (this->_dequeTime); }

int	PmergeMe::parsePositiveInt( const std::string &token ) const
{
	if (token.empty())
		throw PmergeMe::ErrorException("Error");

	size_t	i = 0;
	if (token[0] == '+')
	{
		if (token.size() == 1)
			throw PmergeMe::ErrorException("Error");
		i = 1;
	}
	for (; i < token.size(); i++)
	{
		if (!std::isdigit(static_cast<unsigned char>(token[i])))
			throw PmergeMe::ErrorException("Error");
	}

	errno = 0;
	char	*end = NULL;
	long	value = std::strtol(token.c_str(), &end, 10);
	if (errno == ERANGE || end == token.c_str() || *end != '\0'
		|| value <= 0 || value > std::numeric_limits<int>::max())
		throw PmergeMe::ErrorException("Error");
	return (static_cast<int>(value));
}

void	PmergeMe::parseVector( int ac, char **av )
{
	for (int i = 0; i < ac; i++)
	{
		std::string			arg(av[i]);
		std::istringstream	ss(arg);
		std::string			token;
		bool				foundNumber = false;

		if (arg.empty())
			throw PmergeMe::ErrorException("Error");
		while (ss >> token)
		{
			foundNumber = true;
			_vector.push_back(parsePositiveInt(token));
		}
		if (!foundNumber)
			throw PmergeMe::ErrorException("Error");
	}
}

void	PmergeMe::parseDeque( int ac, char **av )
{
	for (int i = 0; i < ac; i++)
	{
		std::string			arg(av[i]);
		std::istringstream	ss(arg);
		std::string			token;
		bool				foundNumber = false;

		if (arg.empty())
			throw PmergeMe::ErrorException("Error");
		while (ss >> token)
		{
			foundNumber = true;
			_deque.push_back(parsePositiveInt(token));
		}
		if (!foundNumber)
			throw PmergeMe::ErrorException("Error");
	}
}

size_t	PmergeMe::binarySearchVector( const std::vector<Node> &chain, int val, size_t upperBound ) const
{
	size_t	left = 0;
	size_t	right = upperBound;

	while (left < right)
	{
		size_t	mid = left + (right - left) / 2;
		if (chain[mid].val < val)
			left = mid + 1;
		else
			right = mid;
	}
	return (left);
}

void	PmergeMe::fordJohnsonVector( std::vector<Node> &arr )
{
	size_t	n = arr.size();
	if (n <= 1)
		return ;

	size_t	m = n / 2;
	bool	hasStraggler = (n % 2 != 0);
	Node	straggler = hasStraggler ? arr[n - 1] : Node(0, 0);

	std::vector< std::pair<Node, Node> >	pairs;
	std::vector<Node>						winners;
	pairs.reserve(m);
	winners.reserve(m);

	for (size_t i = 0; i < m; i++)
	{
		Node	first = arr[2 * i];
		Node	second = arr[2 * i + 1];
		if (first.val < second.val)
		{
			Node	tmp = first;
			first = second;
			second = tmp;
		}
		pairs.push_back(std::make_pair(first, second));
		winners.push_back(Node(first.val, i));
	}

	fordJohnsonVector(winners);

	std::vector<Node>	mainChain;
	std::vector<Node>	pend;
	std::vector<size_t>	posOfA;
	mainChain.reserve(n);
	pend.reserve(m + (hasStraggler ? 1 : 0));
	posOfA.reserve(m);

	mainChain.push_back(pairs[winners[0].idx].second);
	for (size_t k = 0; k < m; k++)
	{
		size_t	pIdx = winners[k].idx;
		mainChain.push_back(pairs[pIdx].first);
		pend.push_back(pairs[pIdx].second);
		posOfA.push_back(k + 1);
	}
	if (hasStraggler)
		pend.push_back(straggler);

	size_t	prevJacob = 1;
	size_t	currJacob = 3;

	while (prevJacob < pend.size())
	{
		size_t	groupEnd = currJacob;
		if (groupEnd > pend.size())
			groupEnd = pend.size();

		for (size_t j = groupEnd; j > prevJacob; j--)
		{
			size_t	pendIdx = j - 1;
			size_t	upperBound = (pendIdx < m) ? posOfA[pendIdx] : mainChain.size();
			size_t	insPos = binarySearchVector(mainChain, pend[pendIdx].val, upperBound);
			mainChain.insert(mainChain.begin() + static_cast<std::ptrdiff_t>(insPos), pend[pendIdx]);
			for (size_t r = m; r > 0 && posOfA[r - 1] >= insPos; r--)
				posOfA[r - 1]++;
		}
		if (groupEnd == pend.size())
			break ;
		size_t	nextJacob = currJacob + 2 * prevJacob;
		prevJacob = currJacob;
		currJacob = nextJacob;
	}
	arr.swap(mainChain);
}

void	PmergeMe::sortVector( std::vector<int> &vec )
{
	if (vec.size() <= 1)
		return ;

	std::vector<Node>	nodes;
	nodes.reserve(vec.size());
	for (size_t i = 0; i < vec.size(); i++)
		nodes.push_back(Node(vec[i], i));

	fordJohnsonVector(nodes);

	for (size_t i = 0; i < vec.size(); i++)
		vec[i] = nodes[i].val;
}

size_t	PmergeMe::binarySearchDeque( const std::deque<Node> &chain, int val, size_t upperBound ) const
{
	size_t	left = 0;
	size_t	right = upperBound;

	while (left < right)
	{
		size_t	mid = left + (right - left) / 2;
		if (chain[mid].val < val)
			left = mid + 1;
		else
			right = mid;
	}
	return (left);
}

void	PmergeMe::fordJohnsonDeque( std::deque<Node> &arr )
{
	size_t	n = arr.size();
	if (n <= 1)
		return ;

	size_t	m = n / 2;
	bool	hasStraggler = (n % 2 != 0);
	Node	straggler = hasStraggler ? arr[n - 1] : Node(0, 0);

	std::deque< std::pair<Node, Node> >	pairs;
	std::deque<Node>					winners;

	for (size_t i = 0; i < m; i++)
	{
		Node	first = arr[2 * i];
		Node	second = arr[2 * i + 1];
		if (first.val < second.val)
		{
			Node	tmp = first;
			first = second;
			second = tmp;
		}
		pairs.push_back(std::make_pair(first, second));
		winners.push_back(Node(first.val, i));
	}

	fordJohnsonDeque(winners);

	std::deque<Node>	mainChain;
	std::deque<Node>	pend;
	std::deque<size_t>	posOfA;

	mainChain.push_back(pairs[winners[0].idx].second);
	for (size_t k = 0; k < m; k++)
	{
		size_t	pIdx = winners[k].idx;
		mainChain.push_back(pairs[pIdx].first);
		pend.push_back(pairs[pIdx].second);
		posOfA.push_back(k + 1);
	}
	if (hasStraggler)
		pend.push_back(straggler);

	size_t	prevJacob = 1;
	size_t	currJacob = 3;

	while (prevJacob < pend.size())
	{
		size_t	groupEnd = currJacob;
		if (groupEnd > pend.size())
			groupEnd = pend.size();

		for (size_t j = groupEnd; j > prevJacob; j--)
		{
			size_t	pendIdx = j - 1;
			size_t	upperBound = (pendIdx < m) ? posOfA[pendIdx] : mainChain.size();
			size_t	insPos = binarySearchDeque(mainChain, pend[pendIdx].val, upperBound);
			mainChain.insert(mainChain.begin() + static_cast<std::ptrdiff_t>(insPos), pend[pendIdx]);
			for (size_t r = m; r > 0 && posOfA[r - 1] >= insPos; r--)
				posOfA[r - 1]++;
		}
		if (groupEnd == pend.size())
			break ;
		size_t	nextJacob = currJacob + 2 * prevJacob;
		prevJacob = currJacob;
		currJacob = nextJacob;
	}
	arr.swap(mainChain);
}

void	PmergeMe::sortDeque( std::deque<int> &deq )
{
	if (deq.size() <= 1)
		return ;

	std::deque<Node>	nodes;
	for (size_t i = 0; i < deq.size(); i++)
		nodes.push_back(Node(deq[i], i));

	fordJohnsonDeque(nodes);

	for (size_t i = 0; i < deq.size(); i++)
		deq[i] = nodes[i].val;
}

void	PmergeMe::printBefore( int ac, char **av ) const
{
	bool	first = true;
	for (int i = 0; i < ac; i++)
	{
		std::istringstream	ss(av[i]);
		std::string			token;
		while (ss >> token)
		{
			if (!first)
				std::cout << ' ';
			std::cout << parsePositiveInt(token);
			first = false;
		}
	}
	std::cout << std::endl;
}

void	PmergeMe::printVector( const std::vector<int> &vec ) const
{
	for (size_t i = 0; i < vec.size(); i++)
	{
		if (i > 0)
			std::cout << ' ';
		std::cout << vec[i];
	}
	std::cout << std::endl;
}

void	PmergeMe::execute( int ac, char **av )
{
	if (ac < 2)
		throw PmergeMe::ErrorException("Error");

	_vector.clear();
	_deque.clear();

	std::clock_t	startVec = std::clock();
	parseVector(ac - 1, av + 1);
	sortVector(_vector);
	std::clock_t	endVec = std::clock();
	_vectorTime = static_cast<double>(endVec - startVec) / CLOCKS_PER_SEC * 1000000.0;

	std::clock_t	startDeq = std::clock();
	parseDeque(ac - 1, av + 1);
	sortDeque(_deque);
	std::clock_t	endDeq = std::clock();
	_dequeTime = static_cast<double>(endDeq - startDeq) / CLOCKS_PER_SEC * 1000000.0;

	std::cout << "Before: ";
	printBefore(ac - 1, av + 1);
	std::cout << "After:  ";
	printVector(_vector);
	std::cout << "Time to process a range of " << _vector.size()
			  << " elements with std::vector : "
			  << std::fixed << std::setprecision(5) << _vectorTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _deque.size()
			  << " elements with std::deque  : "
			  << std::fixed << std::setprecision(5) << _dequeTime << " us" << std::endl;
}

PmergeMe::ErrorException::ErrorException( const std::string &msg ) : _msg(msg) {}

PmergeMe::ErrorException::~ErrorException( void ) throw() {}

const char	*PmergeMe::ErrorException::what( void ) const throw() { return (_msg.c_str()); }
