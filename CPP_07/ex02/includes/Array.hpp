#ifndef ARRAY_HPP
# define ARRAY_HPP

# include <exception>

template<typename T>
class	Array {
	private:
	T			*_elements;
	unsigned	_size;

	public:
	Array();
	Array(unsigned n);
	Array(const Array& other);
	Array	&operator=(const Array& other);
	~Array();
	const T	operator[](int id) const;
	T	&operator[](int id);
	unsigned	size() const;

	class	IdOutOfBoundsException : public std::exception {
		public:
		virtual const char *what() const throw();
	};
};

# include "Array.tpp"

#endif