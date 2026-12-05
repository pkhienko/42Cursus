#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <deque>
# include <vector>
# include <string>
# include <limits>
# include <iomanip>
# include <cstdlib>
# include <cctype>
# include <cerrno>
# include <cstddef>
# include <ctime>
# include <utility>
# include <sstream>
# include <iostream>
# include <exception>

class PmergeMe
{
	private:
		struct Node {
			int		val;
			size_t	idx;
			Node( int v, size_t i );
		};

		std::vector<int>	_vector;
		std::deque<int>		_deque;
		double				_vectorTime;
		double				_dequeTime;

		// Parsing Helpers
		int		parsePositiveInt( const std::string &token ) const;
		void	parseVector( int ac, char **av );
		void	parseDeque( int ac, char **av );

		// Ford-Johnson for std::vector
		size_t	binarySearchVector( const std::vector<Node> &chain, int val, size_t upperBound ) const;
		void	fordJohnsonVector( std::vector<Node> &arr );
		void	sortVector( std::vector<int> &vec );

		// Ford-Johnson for std::deque
		size_t	binarySearchDeque( const std::deque<Node> &chain, int val, size_t upperBound ) const;
		void	fordJohnsonDeque( std::deque<Node> &arr );
		void	sortDeque( std::deque<int> &deq );

		// Output Helpers
		void	printBefore( int ac, char **av ) const;
		void	printVector( const std::vector<int> &vec ) const;

		// Exception
		class ErrorException : public std::exception {
			protected :
				std::string	_msg;

			public :
				explicit ErrorException( const std::string &msg );
				virtual ~ErrorException( void ) throw();
				virtual const char	*what( void ) const throw();
		};

	public:
		// Constructors
		PmergeMe( void );
		PmergeMe( const PmergeMe &other );

		// Operator Overload
		PmergeMe	&operator=( const PmergeMe &other );

		// Destructor
		~PmergeMe( void );

		// Getters
		double	getVectorTime( void ) const;
		double	getDequeTime( void ) const;

		// Public Method
		void	execute( int ac, char **av );
};

#endif
