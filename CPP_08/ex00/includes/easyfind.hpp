#ifndef EASYFIND_HPP
# define EASYFIND_HPP

# include <algorithm>
# include <iostream>
# include <exception>

class	NotFoundException: public std::exception {
	public:
	virtual const char	*what() const throw() {
		return ("No occurrence found");
	};
};

template<typename T>
typename T::iterator	easyfind(T &container, int toFind) {
	typename T::iterator it = std::find(container.begin(), container.end(), toFind);
	if (it == container.end())
		throw NotFoundException();
	return it;
};

#endif