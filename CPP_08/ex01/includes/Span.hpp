#ifndef SPAN_HPP
# define SPAN_HPP

# include <exception>
# include <vector>
# include <algorithm>
# include <numeric>

class	Span {
	private:
	unsigned			_n;
	std::vector<int>	_elements;
	Span();

	public:
	Span(unsigned n);
	Span(const Span& other);
	Span	&operator=(const Span& other);
	~Span();

	void	addNumber(int num);
	int		shortestSpan();
	int		longestSpan();
	void	addMoreNumbers(std::vector<int>::iterator begin, std::vector<int>::iterator end);

	class	LimitReachedException: public std::exception {
		public:
		virtual const char	*what() const throw();
	};

	class	NotEnoughElementsException: public std::exception {
		public:
		virtual const char	*what() const throw();
	};
};

#endif