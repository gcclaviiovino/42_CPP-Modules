#include "easyfind.hpp"

#include <vector>
#include <list>
#include <deque>
#include <set>
#include <iterator>

static void	title(const std::string &name)
{
	std::cout << "\n\033[1;35m===== " << name << " =====\033[0m" << std::endl;
}

template<typename T>
static void	tryFind(T &container, int toFind)
{
	try
	{
		typename T::iterator	it = easyfind(container, toFind);
		std::cout << "find " << toFind << " -> found " << *it
				  << " at index " << std::distance(container.begin(), it)
				  << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "find " << toFind << " -> exception: " << e.what() << std::endl;
	}
}

static void	testVector(void)
{
	title("std::vector");
	std::vector<int>	v;
	v.push_back(42);
	v.push_back(2);
	v.push_back(34);
	v.push_back(72);

	tryFind(v, 42);		// first element
	tryFind(v, 34);		// middle element
	tryFind(v, 72);		// last element
	tryFind(v, 3);		// not present
}

static void	testList(void)
{
	title("std::list (bidirectional iterators)");
	std::list<int>	l;
	l.push_back(-5);
	l.push_back(0);
	l.push_back(10);

	tryFind(l, -5);		// negative value
	tryFind(l, 0);		// zero
	tryFind(l, 10);
	tryFind(l, 11);		// not present
}

static void	testDeque(void)
{
	title("std::deque");
	std::deque<int>	d;
	for (int i = 0; i < 10; i++)
		d.push_front(i * 3);

	tryFind(d, 27);		// pushed last -> index 0
	tryFind(d, 0);		// pushed first -> last index
	tryFind(d, 4);		// not present
}

static void	testSet(void)
{
	title("std::set (associative, sorted)");
	std::set<int>	s;
	s.insert(30);
	s.insert(10);
	s.insert(20);

	tryFind(s, 10);		// smallest -> index 0 after sorting
	tryFind(s, 30);
	tryFind(s, 25);		// not present
}

static void	testEmpty(void)
{
	title("Empty containers");
	std::vector<int>	v;
	std::list<int>		l;

	tryFind(v, 0);
	tryFind(l, 42);
}

static void	testDuplicates(void)
{
	title("Duplicates: must return the FIRST occurrence");
	std::vector<int>	v;
	v.push_back(1);
	v.push_back(7);
	v.push_back(3);
	v.push_back(7);
	v.push_back(7);

	tryFind(v, 7);		// expected index 1

	std::list<int>	l(v.begin(), v.end());
	tryFind(l, 7);		// expected index 1
}

static void	testModifyThroughIterator(void)
{
	title("Modify element through the returned iterator");
	std::vector<int>	v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);

	std::vector<int>::iterator	it = easyfind(v, 2);
	*it = 200;
	std::cout << "after *it = 200: ";
	for (std::vector<int>::iterator i = v.begin(); i != v.end(); ++i)
		std::cout << *i << " ";
	std::cout << std::endl;
	tryFind(v, 2);		// no longer present
	tryFind(v, 200);
}

static void	testBigContainer(void)
{
	title("Big container (100000 elements)");
	std::vector<int>	v;
	for (int i = 0; i < 100000; i++)
		v.push_back(i);

	tryFind(v, 0);
	tryFind(v, 99999);
	tryFind(v, 100000);	// not present
}

int	main(void)
{
	testVector();
	testList();
	testDeque();
	testSet();
	testEmpty();
	testDuplicates();
	testModifyThroughIterator();
	testBigContainer();
	return (0);
}
