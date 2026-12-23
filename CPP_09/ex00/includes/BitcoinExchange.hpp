#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <algorithm>
# include <map>
# include <string>
# include <iostream>
# include <fstream>
# include <sstream>
# include <cstdlib>
# include <cctype>

enum e_err {
	ERR_OPEN,
	ERR_NEGATIVE,
	ERR_BADINPUT,
	ERR_TOOLARGE,
	ERR_COUNT
};

typedef struct s_date {
	int	year;
	int	month;
	int	day;
}	t_date;

class	bitEx {
	private:
	std::map<t_date, double>	_map;
	t_date					_inDate;
	double					_inVal;

	bool	makeDate(std::string &d, t_date *dest);
	void	printErr(e_err code, const std::string &ctx) const;
	bool	splitLine(const std::string &line, const std::string &sep, std::string &d, std::string &v);
	bool	checkVal(std::string &v);
	void	printRate();
	bool	parseDb(const char *filename);

	public:
	bitEx();
	bitEx(const char *filename);
	bitEx(const bitEx& other);
	bitEx&	operator=(const bitEx& other);
	~bitEx();

	bool	parseFile(const char *filename);

};

bool	operator<(const t_date &a, const t_date &b);

#endif