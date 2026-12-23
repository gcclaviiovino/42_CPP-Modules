#include "BitcoinExchange.hpp"

static const char *g_errMsg[ERR_COUNT] = {
	"Error: could not open file.",
	"Error: not a positive number.",
	"Error: bad input",
	"Error: too large a number."
};

bitEx::bitEx()
	: _map(), _inDate(), _inVal()
{}

bitEx::bitEx(const char *filename) {
	if (!parseDb("data.csv") || !parseFile(filename))
		return ;
}

bitEx::bitEx(const bitEx& other)
	: _map(other._map), _inDate(other._inDate), _inVal(other._inVal)
{}

bitEx	&bitEx::operator=(const bitEx& other) {
	if (this != &other) {
		_map = other._map;
		_inDate = other._inDate;
		_inVal = other._inVal;
	}
	return *this;
}

bitEx::~bitEx()
{}

void	bitEx::printErr(e_err code, const std::string &ctx) const {
	std::cerr << g_errMsg[code];
	if (!ctx.empty())
		std::cerr << " => " << ctx;
	std::cerr << std::endl;
}

bool bitEx::splitLine(const std::string &line, const std::string &sep, std::string &d, std::string &v) {
	std::string::size_type pos = line.find(sep);
	if (pos == std::string::npos)
		return (printErr(ERR_BADINPUT, line), false);
	d = line.substr(0, pos);
	v = line.substr(pos + sep.size());
	return true;
}

bool	bitEx::parseFile(const char *filename) {
	std::ifstream	f(filename);
	if (!f)
		return (printErr(ERR_OPEN, std::string()), false);

	std::string	buff;
	// skip the "date | value" header
	std::getline(f, buff);
	while (std::getline(f, buff)) {
		std::string	d;
		std::string	v;
		if (!splitLine(buff, " | ", d, v))
			continue ;
		if (!makeDate(d, &_inDate))
			continue ;
		if (!checkVal(v))
			continue ;
		printRate();
	}
	return true;
}

static bool	isValidDate(t_date d) {
	bool	bis = false;
	if (d.year % 400 == 0 || (d.year % 4 == 0 && d.year % 100 != 0))
		bis = true;

	if (d.month < 1 || d.month > 12 || d.day < 1 || d.day > 31
		|| ((d.month == 4 || d.month == 6 || d.month == 9 || d.month == 11) && d.day > 30)
		|| (d.month == 2 && ((bis && d.day > 29) || (!bis && d.day > 28))))
		return false;
	return true;
}

bool	bitEx::makeDate(std::string &d, t_date *dest) {
	if (d.size() != 10)
		return (printErr(ERR_BADINPUT, std::string()), false);
	for (size_t i = 0; i < d.size(); ++i) {
		if (i == 4 || i == 7) {
			if (d[i] != '-')
				return (printErr(ERR_BADINPUT, d), false);
		}
		else if (!std::isdigit(static_cast<unsigned char>(d[i])))
			return (printErr(ERR_BADINPUT, d), false);
	}
	t_date	tmp;
	tmp.year = std::atoi(d.substr(0, 4).c_str());
	tmp.month = std::atoi(d.substr(5, 2).c_str());
	tmp.day = std::atoi(d.substr(8, 2).c_str());
	if (!isValidDate(tmp))
		return (printErr(ERR_BADINPUT, d), false);
	*dest = tmp;
	return true;
}

bool	bitEx::checkVal(std::string &v) {
	if (v.empty())
		return (printErr(ERR_BADINPUT, std::string()), false);
	char	*end;
	double	tmp = std::strtod(v.c_str(), &end);
	// wrong string and NaN check
	if (*end != '\0' || tmp != tmp)
		return (printErr(ERR_BADINPUT, v), false);
	if (tmp < 0.0)
		return (printErr(ERR_NEGATIVE, std::string()), false);
	else if (tmp > 1000.0)
		return (printErr(ERR_TOOLARGE, std::string()), false);
	_inVal = tmp;
	return true;
}

bool	bitEx::parseDb(const char *filename) {
	std::ifstream	f(filename);
	if (!f)
		return (printErr(ERR_OPEN, std::string()), false);
	std::string	buff;
	// skip the "date | value" header
	std::getline(f, buff);
	while (std::getline(f, buff)) {
		std::string	d;
		std::string	v;
		if (!splitLine(buff, ",", d, v))
			continue;
		double	rate = std::atof(v.c_str());
		t_date	date;
		if (!makeDate(d, &date))
			continue;
		_map.insert(std::make_pair(date, rate));
	}
	return true;
}

void	bitEx::printRate() {
	std::map<t_date, double>::iterator	it = _map.lower_bound(_inDate);
	if (it == _map.end() || _inDate < it->first) {
		if (it == _map.begin())
			return printErr(ERR_BADINPUT, std::string());
		--it;
	}
	double	res = _inVal * it->second;
	std::ostringstream	os;
	os << _inDate.year << '-';
	if (_inDate.month < 10)
		os << '0';
	os << _inDate.month << '-';
	if (_inDate.day < 10)
		os << '0';
	os << _inDate.day << " => " << _inVal << " = " << res;
	std::cout << os.str() << std::endl;
}

bool	operator<(const t_date &a, const t_date &b) {
	if (a.year != b.year)
		return a.year < b.year;
	if (a.month != b.month)
		return a.month < b.month;
	return a.day < b.day;
}