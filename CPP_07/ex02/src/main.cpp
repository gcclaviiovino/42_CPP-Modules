#include "Array.hpp"
#include <iostream>
#include <string>

// Test title
static void	title(std::string const &str) {
	std::cout << "\n\033[1;35m=== " << str << " ===\033[0m" << std::endl;
}

// Print every element of an array
template<typename T>
static void	print(std::string const &name, Array<T> const &arr) {
	std::cout << name << " (size " << arr.size() << "): ";
	for (unsigned i = 0; i < arr.size(); i += 1)
		std::cout << "[" << arr[i] << "] ";
	std::cout << std::endl;
}

int main()
{
	title("Tip: new int() is value-initialized");
	{
		int	*a = new int();
		std::cout << "*a = " << *a << std::endl;
		delete a;
	}

	title("Default construction: empty array");
	{
		Array<int>	empty;
		std::cout << "size = " << empty.size() << std::endl;
		try {
			std::cout << empty[0] << std::endl;
		}
		catch (std::exception &e) {
			std::cerr << "empty[0]: " << e.what() << std::endl;
		}
	}

	title("Construction with n: elements default-initialized");
	{
		Array<int>			ints(5);
		Array<std::string>	strs(3);
		print("ints", ints);
		print("strs", strs);
	}

	title("Copy constructor: deep copy");
	{
		Array<int>	a(4);
		for (unsigned i = 0; i < a.size(); i += 1)
			a[i] = i * 10;
		Array<int>	b(a);
		a[0] = 42;
		b[3] = -1;
		print("a", a);
		print("b", b);
	}

	title("Assignment operator: deep copy, sizes differ");
	{
		Array<std::string>	a(3);
		Array<std::string>	b(1);
		a[0] = "one";
		a[1] = "two";
		a[2] = "three";
		b[0] = "old";
		b = a;
		a[1] = "CHANGED";
		print("a", a);
		print("b", b);
	}

	title("Self-assignment");
	{
		Array<int>	a(3);
		a[0] = 1;
		a[1] = 2;
		a[2] = 3;
		Array<int>	&ref = a;
		a = ref;
		print("a", a);
	}

	title("Assign empty array over a filled one");
	{
		Array<int>	a(3);
		Array<int>	empty;
		a = empty;
		print("a", a);
	}

	title("Const array: size() and read-only [ ]");
	{
		Array<int>	tmp(3);
		tmp[2] = 7;
		Array<int> const	c(tmp);
		print("c", c);
		std::cout << "c[2] = " << c[2] << std::endl;
	}

	title("Out of bounds access throws std::exception");
	{
		Array<int>	a(3);
		try {
			std::cout << a[3] << std::endl;
		}
		catch (std::exception &e) {
			std::cerr << "a[3]: " << e.what() << std::endl;
		}
		try {
			std::cout << a[-1] << std::endl;
		}
		catch (std::exception &e) {
			std::cerr << "a[-1]: " << e.what() << std::endl;
		}
		try {
			a[100] = 5;
		}
		catch (std::exception &e) {
			std::cerr << "a[100] = 5: " << e.what() << std::endl;
		}
	}

	std::cout << std::endl;
	return 0;
}
