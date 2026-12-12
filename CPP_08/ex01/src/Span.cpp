#include "Span.hpp"

Span::Span()
	: _n(0), _elements(0)
{}

Span::Span(unsigned n)
	: _n(n), _elements()
{}

Span::Span(const Span& other)
	: _n(other._n), _elements(other._elements)
{}

Span	&Span::operator=(const Span& other) {
	if (this != &other) {
		_n = other._n;
		_elements = other._elements;
	}
	return *this;
}

Span::~Span()
{}

void	Span::addNumber(int num) {
	if (_elements.size() == _n)
		throw LimitReachedException();
	_elements.insert(_elements.end(), num);
}

void	Span::addMoreNumbers(std::vector<int>::iterator begin, std::vector<int>::iterator end) {
	if (_elements.size() + (end - begin) > _n)
		throw LimitReachedException();
	for (std::vector<int>::iterator it = begin; it != end; it++)
		addNumber(*it);
}

int	Span::shortestSpan() {
	if (_elements.size() < 2)
		throw NotEnoughElementsException();

	std::vector<int>	tmp = _elements;
	std::sort(tmp.begin(), tmp.end());
	std::vector<int>	diffs(tmp.size());
	std::adjacent_difference(tmp.begin(), tmp.end(), diffs.begin());

	return *std::min_element(diffs.begin() + 1, diffs.end());
}

int	Span::longestSpan() {
	if (_elements.size() < 2)
		throw NotEnoughElementsException();

	return (*std::max_element(_elements.begin(), _elements.end())
	- *std::min_element(_elements.begin(), _elements.end()));
}

const char	*Span::LimitReachedException::what() const throw() {
	return "Span: limit reached, cannot add more numbers";
}

const char	*Span::NotEnoughElementsException::what() const throw() {
	return "Span: not enough elements to find a span";
}
