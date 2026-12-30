#include "RPN.hpp"

rpn::rpn()
	: _expr()
{}

rpn::rpn(const char *in) {
	if (!parseExpr(in))
		throw InputErr();
}

rpn::rpn(const rpn& other)
	: _expr(other._expr)
{}

rpn	&rpn::operator=(const rpn& other) {
	if (this != &other)
		_expr = other._expr;
	return *this;
}

rpn::~rpn()
{}

const char	*rpn::InputErr::what() const throw() {
	return ("Error");
}


e_op	rpn::getOp(char s) {
	switch (s) {
		case '+':
			return ADD;
		case '-':
			return SUB;
		case '*':
			return MULT;
		case '/':
			return DIV;
		default:
			return NONE;
	}
}

long	rpn::makeExpr(long f, e_op op, long s) {
	switch (op) {
		case ADD:
			return f + s;
		case SUB:
			return f - s;
		case MULT:
			return f * s;
		case DIV:
			if (s == 0)
				throw InputErr();
			return f / s;
		default:
			return 0;
	}

}

bool	rpn::parseExpr(const char *in) {
	if (!in)
		return false;
	std::stringstream	ss(in);
	std::string	val;
	while (ss >> val) {
		if (val.length() > 1)
			return false;
		if (std::isdigit(val[0]))
			_expr.push(std::atoi(val.c_str()));
		else {
			e_op op = getOp(val[0]);
			if (op == NONE)
				return false;
			if (_expr.size() < 2)
				return false;
			int	s = _expr.top();
			_expr.pop();
			int	f = _expr.top();
			long res = makeExpr(f, op, s);
			if (res < std::numeric_limits<int>::min() || res > std::numeric_limits<int>::max())
				return false;
			_expr.pop();
			_expr.push(res);
		}
	}
	if (_expr.size() != 1)
		return false;
	std::cout << _expr.top() << std::endl;
	return true;
}