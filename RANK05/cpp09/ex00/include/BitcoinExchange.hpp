#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <map>
# include <string>

class BitcoinExchange {
	private :
		std::map<std::string, double>	_data;

		// Private Methods
		void		readData( void );
		void		executeLine( const std::string &line );
		void		calculateValue( const std::string &date, double value ) const;
		bool		isValidDate( const std::string &date ) const;
		double		parseValue( const std::string &line, const std::string &valueStr ) const;

	public :
		// Constructors
		BitcoinExchange( void );
		BitcoinExchange( const BitcoinExchange &other );

		// Operator Overload
		BitcoinExchange	&operator=( const BitcoinExchange &other );

		// Destructor
		~BitcoinExchange( void );

		// Public Method
		void	run( const std::string &filename );
};

#endif
