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

static void	check(bool ok, const std::string &msg) {
	if (ok) {
		std::cout << MINT << "[OK] " << RESET << msg << std::endl;
		g_passed++;
	} else {
		std::cout << PINK << "[KO] " << RESET << msg << std::endl;
		g_failed++;
	}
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
	check(mOut == lOut, "MutantStack and std::list outputs are identical");
}

static void	testStackApi() {
	title("std::stack member functions");
	MutantStack<int> ms;

	check(ms.empty(), "new stack is empty()");
	check(ms.size() == 0, "new stack size() == 0");
	check(ms.begin() == ms.end(), "begin() == end() on empty stack");

	ms.push(1);
	ms.push(2);
	ms.push(3);
	check(!ms.empty(), "not empty() after 3 push()");
	check(ms.size() == 3, "size() == 3");
	check(ms.top() == 3, "top() == 3 (last pushed)");

	ms.top() = 42;
	check(ms.top() == 42, "top() returns a reference (top() = 42)");

	ms.pop();
	check(ms.top() == 2 && ms.size() == 2, "pop() removes the top");
	ms.pop();
	ms.pop();
	check(ms.empty(), "empty() after popping everything");
}

static void	testIterators() {
	title("Iterators");
	MutantStack<int> ms;
	for (int i = 1; i <= 5; i++)
		ms.push(i * 10);
	std::cout << BUTTER << "stack (bottom -> top): " << RESET << dump(ms) << std::endl;

	check(*ms.begin() == 10, "*begin() is the bottom element (10)");
	check(*(--ms.end()) == ms.top(), "*(--end()) is the top element");
	check(std::distance(ms.begin(), ms.end()) == static_cast<long>(ms.size()),
		"distance(begin, end) == size()");

	MutantStack<int>::iterator it = ms.begin();
	it++;
	check(*it == 20, "post-increment it++");
	it--;
	check(*it == 10, "post-decrement it--");
	check(it[2] == 30 && *(it + 4) == 50, "random access: it[2], it + 4");

	for (MutantStack<int>::iterator i = ms.begin(); i != ms.end(); ++i)
		*i += 1;
	std::cout << BUTTER << "after +1 via iterator:  " << RESET << dump(ms) << std::endl;
	check(ms.top() == 51, "modifying through iterator changes the stack");

	// Reverse iteration: top -> bottom, which is the order pop() would give
	std::ostringstream rev;
	for (MutantStack<int>::reverse_iterator r = ms.rbegin(); r != ms.rend(); ++r)
		rev << *r << " ";
	std::cout << BUTTER << "reverse (top -> bottom): " << RESET << rev.str() << std::endl;
	check(*ms.rbegin() == ms.top(), "*rbegin() == top()");
	check(rev.str() == "51 41 31 21 11 ", "reverse_iterator walks top -> bottom");

	// Const iteration
	const MutantStack<int> &cref = ms;
	int sum = 0;
	for (MutantStack<int>::const_iterator c = cref.begin(); c != cref.end(); ++c)
		sum += *c;
	check(sum == 155, "const_iterator on a const stack (sum == 155)");
	check(*cref.rbegin() == 51, "const_reverse_iterator on a const stack");
}

static void	testAlgorithms() {
	title("STL algorithms");
	MutantStack<int> ms;
	int values[] = {4, 8, 15, 16, 23, 42};
	for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++)
		ms.push(values[i]);

	check(std::find(ms.begin(), ms.end(), 23) != ms.end(), "std::find finds 23");
	check(std::find(ms.begin(), ms.end(), 99) == ms.end(), "std::find does not find 99");
	check(std::accumulate(ms.begin(), ms.end(), 0) == 108, "std::accumulate == 108");
	check(*std::max_element(ms.begin(), ms.end()) == 42, "std::max_element == 42");
	check(std::count(ms.begin(), ms.end(), 8) == 1, "std::count(8) == 1");

	std::vector<int> v(ms.begin(), ms.end());
	check(v.size() == ms.size() && std::equal(v.begin(), v.end(), ms.begin()),
		"build a std::vector from the iterator range");

	std::reverse(ms.begin(), ms.end());
	std::cout << BUTTER << "after std::reverse: " << RESET << dump(ms) << std::endl;
	check(ms.top() == 4, "std::reverse changes top() to 4");

	std::sort(ms.begin(), ms.end());
	check(ms.top() == 42, "std::sort puts the largest on top");
}

static void	testCopies() {
	title("Copy constructor & assignment");
	MutantStack<int> a;
	a.push(1);
	a.push(2);
	a.push(3);

	MutantStack<int> b(a);
	check(b.size() == 3 && dump(a) == dump(b), "copy constructor copies the contents");
	b.push(4);
	*b.begin() = 100;
	check(a.size() == 3 && *a.begin() == 1, "copy is deep (changing the copy leaves the original intact)");

	MutantStack<int> c;
	c.push(99);
	c = a;
	check(c.size() == 3 && dump(c) == dump(a), "operator= copies the contents");
	c.pop();
	check(a.size() == 3, "assignment is deep");

	MutantStack<int> &alias = c;
	c = alias;
	check(c.size() == 2, "self-assignment is safe");

	std::stack<int> s(a);
	check(s.size() == 3 && s.top() == 3, "converts to std::stack<int>");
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
	check(joined == "butchering the original stack", "string iteration bottom -> top");
	check(ms.top() == "stack", "top() == \"stack\"");
	check(ms.begin()->size() == 10, "operator-> works (begin()->size() == 10)");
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
	check(ms.size() == static_cast<size_t>(n), "size() == 100000");
	check(std::equal(ms.begin(), ms.end(), lst.begin()), "same contents as std::list");
	check(std::equal(ms.rbegin(), ms.rend(), lst.rbegin()), "same reversed contents as std::list");

	for (int i = 0; i < n / 2; i++) {
		ms.pop();
		lst.pop_back();
	}
	check(ms.size() == lst.size() && ms.top() == lst.back(), "still matches std::list after 50000 pop()");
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
