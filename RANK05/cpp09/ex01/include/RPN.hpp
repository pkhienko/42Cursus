#ifndef RPN_HPP
# define RPN_HPP

# include <string>

class RPN {
	private :
		long	calculate( long lhs, long rhs, char op ) const;

	public :
		// Constructors
		RPN( void );
		RPN( const RPN &other );

		// Operator Overload
		RPN	&operator=( const RPN &other );

		// Destructor
		~RPN( void );

		// Public Method
		void	execute( const std::string &expression );
};

#endif
