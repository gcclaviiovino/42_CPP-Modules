#ifndef RPN_HPP
# define RPN_HPP

# include <stack>
# include <string>
# include <iostream>
# include <sstream>
# include <limits>
# include <cstdlib>
# include <exception>

enum	e_op {
	ADD,
	SUB,
	MULT,
	DIV,
	NONE
};

class	rpn {
	private:
	std::stack<int>	_expr;
	bool	parseExpr(const char *in);
	e_op	getOp(char s);
	long	makeExpr(long f, e_op op, long s);

	public:
	rpn();
	rpn(const char *input);
	rpn(const rpn& other);
	rpn&	operator=(const rpn& other);
	~rpn();

	class InputErr : public std::exception {
		public:
		virtual const char *what() const throw();
	};
};

#endif