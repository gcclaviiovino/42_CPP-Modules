#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter()
{}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
	(void)other;
}

ScalarConverter&	ScalarConverter::operator=(const ScalarConverter &other) {
	(void)other;
	return *this;
}

ScalarConverter::~ScalarConverter()
{}

static e_type	numberType(const std::string &str)
{
	size_t	i = (str[0] == '+' || str[0] == '-') ? 1 : 0;
	size_t	end = str.length();
	bool	hasDigit = false;
	bool	hasDot = false;
	bool	hasF = false;

	if (end > i && str[end - 1] == 'f')
	{
		hasF = true;
		end--;
	}
	for (; i < end; i++) {
		if (std::isdigit(static_cast<unsigned char>(str[i])))
			hasDigit = true;
		else if (str[i] == '.' && !hasDot)
			hasDot = true;
		else
			return ERROR;
	}
	if (!hasDigit || (hasF && !hasDot))
		return ERROR;
	if (hasF)
		return FLOAT;
	return hasDot ? DOUBLE : INT;
}

static bool	isPseudo(const std::string &str)
{
	std::string	check = str;
	if (check[0] == '+' || check[0] == '-')
		check = check.substr(1);

	return (check == "inf" || check == "inff" || check == "nan" || check == "nanf");
}

static e_type	parse_input(const std::string &input) {
	if (input.empty())
		return ERROR;
	if (input.length() == 1 && !std::isdigit(static_cast<unsigned char>(input[0])))
		return CHAR;
	if (isPseudo(input))
	{
		if (input.find("anf") != std::string::npos || input.find("nff") != std::string::npos)
			return PSEUDOF;
		return PSEUDO;
	}
	return numberType(input);
}

static void	pseudo_case(const std::string &lit, enum e_type type) {
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;

	if (type == PSEUDO)
		std::cout << "float: " << lit << "f" << std::endl;
	else
		std::cout << "float: " << lit << std::endl;
	if (lit[lit.length() - 1] == 'f' && type == PSEUDOF)
		std::cout << "double: " << lit.substr(0, lit.length() - 1) << std::endl;
	else
		std::cout << "double: " << lit << std::endl;
}

static void	error_case()
{
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
}

static void	display_all(double d, float f)
{
	const double	floatMax = std::numeric_limits<float>::max();
	const double	doubleMax = std::numeric_limits<double>::max();

	std::cout << "char: ";
	if (d <= -1.0 || d >= 128.0)
		std::cout << "impossible" << std::endl;
	else if (!std::isprint(static_cast<int>(d)))
		std::cout << "Non displayable" << std::endl;
	else
		std::cout << "'" << static_cast<char>(d) << "'" << std::endl;

	std::cout << "int: ";
	if (d < std::numeric_limits<int>::min() || d > std::numeric_limits<int>::max())
		std::cout << "impossible" << std::endl;
	else
		std::cout << static_cast<int>(d) << std::endl;

	std::cout << std::fixed << std::setprecision(1);

	std::cout << "float: ";
	if (d < -floatMax || d > floatMax)
		std::cout << "impossible" << std::endl;
	else
		std::cout << f << "f" << std::endl;

	std::cout << "double: ";
	if (d < -doubleMax || d > doubleMax)
		std::cout << "impossible" << std::endl;
	else
		std::cout << d << std::endl;
}

void	ScalarConverter::convert(const std::string &lit) {
	e_type	type = parse_input(lit);

	switch (type) {
		case CHAR:
		{
			char	c = lit[0];
			display_all(static_cast<double>(c), static_cast<float>(c));
			break;
		}
		case INT:
		{
			double	d = strtod(lit.c_str(), NULL);
			if (d < std::numeric_limits<int>::min() || d > std::numeric_limits<int>::max())
			{
				display_all(d, static_cast<float>(d));
				break;
			}
			int		i = static_cast<int>(strtol(lit.c_str(), NULL, 10));
			display_all(static_cast<double>(i), static_cast<float>(i));
			break;
		}
		case FLOAT:
		{
			float	f = strtof(lit.c_str(), NULL);
			display_all(static_cast<double>(f), f);
			break;
		}
		case DOUBLE:
		{
			double	d = strtod(lit.c_str(), NULL);
			display_all(d, static_cast<float>(d));
			break;
		}
		case PSEUDO:
		case PSEUDOF:
			pseudo_case(lit, type);
			break;
		case ERROR:
			error_case();
			break;
	}
}
