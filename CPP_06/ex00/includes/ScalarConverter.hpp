#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP

# include <string>
# include <iostream>
# include <stdlib.h>
# include <cctype>
# include <limits>
# include <iomanip>

class	ScalarConverter {
	private:
	ScalarConverter();
	ScalarConverter( const ScalarConverter &other );
	ScalarConverter&	operator=( const ScalarConverter &other );
	~ScalarConverter();

	public:
	static void	convert(const std::string &lit);
};

enum e_type {
	CHAR,
	INT,
	DOUBLE,
	FLOAT,
	PSEUDO,
	PSEUDOF,
	ERROR
};

#endif