#include "iter.hpp"
#include <iostream>
#include <string>
#include <cctype>

// Helper functions to test third parameter
template<typename T>
void	print(T const &elem) {
	std::cout << "[" << elem << "] ";
}

template<typename T>
void	foo(T &arg) {
	T fixed = 'a';
	if (arg > fixed)
		std::cout << "Foo" << std::endl;
	else
		std::cout << "Boo" << std::endl;
}

template<typename T>
void	increment(T &elem) {
	elem++;
}

void	toUpper(std::string &str) {
	for (size_t i = 0; i < str.size(); i++)
		str[i] = std::toupper(static_cast<unsigned char>(str[i]));
}

void	printLen(std::string const &str) {
	std::cout << str << "(" << str.size() << ") ";
}

class Point {
	public:
		int x;
		int y;
};

std::ostream	&operator<<(std::ostream &os, Point const &p) {
	return os << p.x << "," << p.y;
}

void	movePoint(Point &p) {
	p.x += 10;
	p.y -= 10;
}

// Test title
static void	title(std::string const &str) {
	std::cout << "\n\033[1;35m=== " << str << " ===\033[0m" << std::endl;
}

// Tests
int	main(void) {
	{
		title("int array: const ref (print) / non-const ref (increment)");
		int	arr[] = {0, 1, 2, 3, 4};
		size_t	len = sizeof(arr) / sizeof(arr[0]);

		std::cout << "before:  ";
		::iter(arr, len, print<int>);
		std::cout << std::endl;

		::iter(arr, len, increment<int>);

		std::cout << "after:   ";
		::iter(arr, len, print<int>);
		std::cout << "  (expected: [1] [2] [3] [4] [5])" << std::endl;
	}
	{
		title("double array");
		double	arr[] = {1.5, -2.25, 42.0};

		::iter(arr, 3, increment<double>);
		::iter(arr, 3, print<double>);
		std::cout << "  (expected: [2.5] [-1.25] [43])" << std::endl;
	}
	{
		title("char array");
		char	arr[] = {'a', 'b', 'y'};

		::iter(arr, 3, increment<char>);
		::iter(arr, 3, print<char>);
		std::cout << "  (expected: [b] [c] [z])" << std::endl;
	}
	{
		title("std::string array: non-template functions");
		std::string	arr[] = {"hello", "template", "world"};

		::iter(arr, 3, printLen);
		std::cout << std::endl;
		::iter(arr, 3, toUpper);
		::iter(arr, 3, print<std::string>);
		std::cout << "  (expected: [HELLO] [TEMPLATE] [WORLD])" << std::endl;
	}
	{
		title("const array: only const ref functions allowed");
		const int	arr[] = {10, 20, 30};

		::iter(arr, 3, print<int>);
		std::cout << "  (expected: [10] [20] [30])" << std::endl;
		// ::iter(arr, 3, increment<int>);	// test, it shouldn't compile
	}
	{
		title("custom class (Point)");
		Point	arr[2];
		arr[0].x = 1; arr[0].y = 2;
		arr[1].x = 3; arr[1].y = 4;

		::iter(arr, 2, movePoint);
		::iter(arr, 2, print<Point>);
		std::cout << "  (expected: [11,-8] [13,-6])" << std::endl;
	}
	{
		title("partial length (only first 2 elements)");
		int	arr[] = {0, 0, 0, 0};

		::iter(arr, 2, increment<int>);
		::iter(arr, 4, print<int>);
		std::cout << "  (expected: [1] [1] [0] [0])" << std::endl;
	}
	{
		title("compares each element with 'a' (97)");
		int		nums[] = {10, 97, 200};
		char	chars[] = {'A', 'a', 'z'};

		::iter(nums, 3, foo<int>);
		std::cout << "(expected: Boo Boo Foo)" << std::endl;
		::iter(chars, 3, foo<char>);
		std::cout << "(expected: Boo Boo Foo)" << std::endl;
	}
	{
		title("edge cases: length 0 and NULL array");
		int	arr[] = {1, 2, 3};
		int	*null = NULL;

		::iter(arr, 0, print<int>);
		std::cout << "len 0: nothing printed above (ok)" << std::endl;
		::iter(null, 5, print<int>);
		std::cout << "NULL array: no crash (ok)" << std::endl;
	}
	return (0);
}
