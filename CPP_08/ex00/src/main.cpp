#include "easyfind.hpp"

#include <vector>
#include <list>
#include <deque>
#include <set>
#include <iterator>
#include <string>
#include <sstream>

#define MINT		"\033[38;5;121m"
#define PINK		"\033[38;5;218m"
#define LAVENDER	"\033[1;3;38;5;183m"
#define RESET		"\033[0m"

#define NOT_FOUND	-1

static int	g_passed = 0;
static int	g_failed = 0;

static void	title(const std::string &name)
{
	std::cout << std::endl << LAVENDER << "===== " << name << " =====" << RESET << std::endl;
}

// Text version of any value, used both to compare and to display it
template<typename T>
static std::string	str(const T &value)
{
	std::ostringstream oss;
	oss << std::boolalpha << value;
	return oss.str();
}

template<typename T, typename U>
static void	check(const std::string &msg, const T &result, const U &expected)
{
	const std::string	res = str(result);
	const std::string	exp = str(expected);
	const bool			ok = (res == exp);

	std::cout << (ok ? MINT "[OK] " : PINK "[KO] ") << RESET << msg
			  << " | result: " << res << " | expected: " << exp << std::endl;
	if (ok)
		g_passed++;
	else
		g_failed++;
}

static std::string	foundAt(int value, long index)
{
	return "found " + str(value) + " at index " + str(index);
}

// expectedIndex is the position where toFind should be, or NOT_FOUND
template<typename T>
static void	tryFind(T &container, int toFind, long expectedIndex)
{
	std::string	result;
	std::string	expected = NotFoundException().what();

	if (expectedIndex != NOT_FOUND)
		expected = foundAt(toFind, expectedIndex);
	try
	{
		typename T::iterator	it = easyFind(container, toFind);
		result = foundAt(*it, std::distance(container.begin(), it));
	}
	catch (const std::exception &e)
	{
		result = e.what();
	}
	check("find " + str(toFind), result, expected);
}

static void	testVector(void)
{
	title("std::vector");
	std::vector<int>	v;
	v.push_back(42);
	v.push_back(2);
	v.push_back(34);
	v.push_back(72);

	tryFind(v, 42, 0);		// first element
	tryFind(v, 34, 2);		// middle element
	tryFind(v, 72, 3);		// last element
	tryFind(v, 3, NOT_FOUND);		// not present
}

static void	testList(void)
{
	title("std::list (bidirectional iterators)");
	std::list<int>	l;
	l.push_back(-5);
	l.push_back(0);
	l.push_back(10);

	tryFind(l, -5, 0);		// negative value
	tryFind(l, 0, 1);		// zero
	tryFind(l, 10, 2);
	tryFind(l, 11, NOT_FOUND);		// not present
}

static void	testDeque(void)
{
	title("std::deque");
	std::deque<int>	d;
	for (int i = 0; i < 10; i++)
		d.push_front(i * 3);

	tryFind(d, 27, 0);		// pushed last -> index 0
	tryFind(d, 0, 9);		// pushed first -> last index
	tryFind(d, 4, NOT_FOUND);		// not present
}

static void	testSet(void)
{
	title("std::set (associative, sorted)");
	std::set<int>	s;
	s.insert(30);
	s.insert(10);
	s.insert(20);

	tryFind(s, 10, 0);		// smallest -> index 0 after sorting
	tryFind(s, 30, 2);
	tryFind(s, 25, NOT_FOUND);		// not present
}

static void	testEmpty(void)
{
	title("Empty containers");
	std::vector<int>	v;
	std::list<int>		l;

	tryFind(v, 0, NOT_FOUND);
	tryFind(l, 42, NOT_FOUND);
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

	tryFind(v, 7, 1);

	std::list<int>	l(v.begin(), v.end());
	tryFind(l, 7, 1);
}

static void	testModifyThroughIterator(void)
{
	title("Modify element through the returned iterator");
	std::vector<int>	v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);

	std::vector<int>::iterator	it = easyFind(v, 2);
	*it = 200;
	std::ostringstream	content;
	for (std::vector<int>::iterator i = v.begin(); i != v.end(); ++i)
		content << *i << " ";
	check("content after *it = 200", content.str(), "1 200 3 ");
	tryFind(v, 2, NOT_FOUND);		// no longer present
	tryFind(v, 200, 1);
}

static void	testBigContainer(void)
{
	title("Big container (100000 elements)");
	std::vector<int>	v;
	for (int i = 0; i < 100000; i++)
		v.push_back(i);

	tryFind(v, 0, 0);
	tryFind(v, 99999, 99999);
	tryFind(v, 100000, NOT_FOUND);	// not present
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

	std::cout << std::endl << LAVENDER << "===== Summary =====" << RESET << std::endl;
	std::cout << MINT << "Passed: " << g_passed << RESET << "  "
			  << (g_failed ? PINK : MINT) << "Failed: " << g_failed << RESET << std::endl;
	return (g_failed != 0);
}
