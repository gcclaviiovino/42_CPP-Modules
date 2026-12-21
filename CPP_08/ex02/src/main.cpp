#include "MutantStack.hpp"
#include <list>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <numeric>

#define MINT		"\033[38;5;121m"
#define PINK		"\033[38;5;218m"
#define SKY			"\033[38;5;117m"
#define BUTTER		"\033[38;5;229m"
#define LAVENDER	"\033[1;3;38;5;183m"
#define RESET		"\033[0m"

static int	g_passed = 0;
static int	g_failed = 0;

static void	title(const std::string &s) {
	std::cout << std::endl << LAVENDER << "===== " << s << " =====" << RESET << std::endl;
}

// Text version of any value, used both to compare and to display it
template<typename T>
static std::string	str(const T &value) {
	std::ostringstream oss;
	oss << std::boolalpha << value;
	return oss.str();
}

template<typename T, typename U>
static void	check(const std::string &msg, const T &result, const U &expected) {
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

// Prints the contents of any container from bottom to top, e.g. "[ 1 2 3 ]"
template<typename C>
static std::string	dump(const C &c) {
	std::ostringstream oss;
	oss << "[ ";
	for (typename C::const_iterator it = c.begin(); it != c.end(); ++it)
		oss << *it << " ";
	oss << "]";
	return oss.str();
}

static std::string	subjectMutantStack() {
	std::ostringstream out;
	MutantStack<int>	mstack;

	mstack.push(5);
	mstack.push(17);
	out << mstack.top() << std::endl;
	mstack.pop();
	out << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	//[...]
	mstack.push(0);

	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite) {
		out << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
	return out.str();
}

static std::string	subjectList() {
	std::ostringstream out;
	std::list<int>	lst;

	lst.push_back(5);
	lst.push_back(17);
	out << lst.back() << std::endl;
	lst.pop_back();
	out << lst.size() << std::endl;
	lst.push_back(3);
	lst.push_back(5);
	lst.push_back(737);
	//[...]
	lst.push_back(0);

	std::list<int>::iterator it = lst.begin();
	std::list<int>::iterator ite = lst.end();
	++it;
	--it;
	while (it != ite) {
		out << *it << std::endl;
		++it;
	}
	std::list<int> l(lst);
	return out.str();
}

static void	testSubject() {
	title("Subject test: MutantStack vs std::list");

	std::string mOut = subjectMutantStack();
	std::string lOut = subjectList();

	std::cout << SKY << "MutantStack output:" << RESET << std::endl << mOut;
	std::cout << SKY << "std::list output:" << RESET << std::endl << lOut;
	// one line each, so they fit in the result | expected display
	std::replace(mOut.begin(), mOut.end(), '\n', ' ');
	std::replace(lOut.begin(), lOut.end(), '\n', ' ');
	check("MutantStack vs std::list", mOut, lOut);
}

static void	testStackApi() {
	title("std::stack member functions");
	MutantStack<int> ms;

	check("new stack empty()", ms.empty(), true);
	check("new stack size()", ms.size(), 0);
	check("begin() == end() on empty stack", ms.begin() == ms.end(), true);

	ms.push(1);
	ms.push(2);
	ms.push(3);
	check("empty() after 3 push()", ms.empty(), false);
	check("size() after 3 push()", ms.size(), 3);
	check("top() is the last pushed", ms.top(), 3);

	ms.top() = 42;
	check("top() after top() = 42", ms.top(), 42);

	ms.pop();
	check("top() after pop()", ms.top(), 2);
	check("size() after pop()", ms.size(), 2);
	ms.pop();
	ms.pop();
	check("empty() after popping everything", ms.empty(), true);
}

static void	testIterators() {
	title("Iterators");
	MutantStack<int> ms;
	for (int i = 1; i <= 5; i++)
		ms.push(i * 10);
	std::cout << BUTTER << "stack (bottom -> top): " << RESET << dump(ms) << std::endl;

	check("*begin() is the bottom element", *ms.begin(), 10);
	check("*(--end()) is the top element", *(--ms.end()), 50);
	check("distance(begin, end) is size()", std::distance(ms.begin(), ms.end()), ms.size());

	MutantStack<int>::iterator it = ms.begin();
	it++;
	check("post-increment it++", *it, 20);
	it--;
	check("post-decrement it--", *it, 10);
	check("random access it[2]", it[2], 30);
	check("random access *(it + 4)", *(it + 4), 50);

	for (MutantStack<int>::iterator i = ms.begin(); i != ms.end(); ++i)
		*i += 1;
	std::cout << BUTTER << "after +1 via iterator:  " << RESET << dump(ms) << std::endl;
	check("top() after modifying through iterator", ms.top(), 51);

	// Reverse iteration: top -> bottom, which is the order pop() would give
	std::ostringstream rev;
	for (MutantStack<int>::reverse_iterator r = ms.rbegin(); r != ms.rend(); ++r)
		rev << *r << " ";
	std::cout << BUTTER << "reverse (top -> bottom): " << RESET << rev.str() << std::endl;
	check("*rbegin() is top()", *ms.rbegin(), ms.top());
	check("reverse_iterator walks top -> bottom", rev.str(), "51 41 31 21 11 ");

	// Const iteration
	const MutantStack<int> &cref = ms;
	int sum = 0;
	for (MutantStack<int>::const_iterator c = cref.begin(); c != cref.end(); ++c)
		sum += *c;
	check("sum with const_iterator on a const stack", sum, 155);
	check("const_reverse_iterator on a const stack", *cref.rbegin(), 51);
}

static void	testAlgorithms() {
	title("STL algorithms");
	MutantStack<int> ms;
	int values[] = {4, 8, 15, 16, 23, 42};
	for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++)
		ms.push(values[i]);

	check("std::find finds 23", std::find(ms.begin(), ms.end(), 23) != ms.end(), true);
	check("std::find finds 99", std::find(ms.begin(), ms.end(), 99) != ms.end(), false);
	check("std::accumulate", std::accumulate(ms.begin(), ms.end(), 0), 108);
	check("std::max_element", *std::max_element(ms.begin(), ms.end()), 42);
	check("std::count of 8", std::count(ms.begin(), ms.end(), 8), 1);

	std::vector<int> v(ms.begin(), ms.end());
	check("std::vector built from the iterator range", dump(v), dump(ms));

	std::reverse(ms.begin(), ms.end());
	std::cout << BUTTER << "after std::reverse: " << RESET << dump(ms) << std::endl;
	check("top() after std::reverse", ms.top(), 4);

	std::sort(ms.begin(), ms.end());
	check("top() after std::sort", ms.top(), 42);
}

static void	testCopies() {
	title("Copy constructor & assignment");
	MutantStack<int> a;
	a.push(1);
	a.push(2);
	a.push(3);

	MutantStack<int> b(a);
	check("copy constructor copies the contents", dump(b), "[ 1 2 3 ]");
	b.push(4);
	*b.begin() = 100;
	check("original after changing the copy", dump(a), "[ 1 2 3 ]");

	MutantStack<int> c;
	c.push(99);
	c = a;
	check("operator= copies the contents", dump(c), "[ 1 2 3 ]");
	c.pop();
	check("original after pop() on the assigned one", dump(a), "[ 1 2 3 ]");

	MutantStack<int> &alias = c;
	c = alias;
	check("content after self-assignment", dump(c), "[ 1 2 ]");

	std::stack<int> s(a);
	check("std::stack<int> copy: size()", s.size(), 3);
	check("std::stack<int> copy: top()", s.top(), 3);
}

static void	testStrings() {
	title("MutantStack<std::string>");
	MutantStack<std::string> ms;
	ms.push("butchering");
	ms.push("the");
	ms.push("original");
	ms.push("stack");

	std::string joined;
	for (MutantStack<std::string>::iterator it = ms.begin(); it != ms.end(); ++it)
		joined += *it + (it + 1 != ms.end() ? " " : "");
	std::cout << BUTTER << "joined: " << RESET << joined << std::endl;
	check("string iteration bottom -> top", joined, "butchering the original stack");
	check("top()", ms.top(), "stack");
	check("operator->: begin()->size()", ms.begin()->size(), 10);
}

static void	testBig() {
	title("Large stack (100000 elements)");
	MutantStack<int>	ms;
	std::list<int>		lst;
	const int			n = 100000;

	for (int i = 0; i < n; i++) {
		ms.push(i);
		lst.push_back(i);
	}
	check("size()", ms.size(), n);
	check("same contents as std::list", std::equal(ms.begin(), ms.end(), lst.begin()), true);
	check("same reversed contents as std::list", std::equal(ms.rbegin(), ms.rend(), lst.rbegin()), true);

	for (int i = 0; i < n / 2; i++) {
		ms.pop();
		lst.pop_back();
	}
	check("size() after 50000 pop()", ms.size(), lst.size());
	check("top() after 50000 pop()", ms.top(), lst.back());
}

int	main() {
	testSubject();
	testStackApi();
	testIterators();
	testAlgorithms();
	testCopies();
	testStrings();
	testBig();

	std::cout << std::endl << LAVENDER << "===== Summary =====" << RESET << std::endl;
	std::cout << MINT << "Passed: " << g_passed << RESET << "  "
			  << (g_failed ? PINK : MINT) << "Failed: " << g_failed << RESET << std::endl;
	return g_failed != 0;
}
