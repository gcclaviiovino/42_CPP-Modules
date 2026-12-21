#include "Span.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <sstream>

#define MINT		"\033[38;5;121m"
#define PINK		"\033[38;5;218m"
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

#define LIMIT_REACHED	Span::LimitReachedException().what()
#define NOT_ENOUGH		Span::NotEnoughElementsException().what()

// These return what happened as text: the value / "added", or the exception message
static std::string	trySpan(Span &sp, int (Span::*span)()) {
	try { return str((sp.*span)()); }
	catch (std::exception &e) { return e.what(); }
}

static std::string	tryAdd(Span &sp, int num) {
	try { sp.addNumber(num); return "added"; }
	catch (std::exception &e) { return e.what(); }
}

static std::string	tryAddRange(Span &sp, std::vector<int> &v) {
	try { sp.addMoreNumbers(v.begin(), v.end()); return "added"; }
	catch (std::exception &e) { return e.what(); }
}

// Builds start, start+step, start+2*step, ... in random order, so the
// expected spans are known: shortest == step, longest == (size-1)*step
static std::vector<int>	shuffledSequence(unsigned size, int start, int step) {
	std::vector<int> v;
	for (unsigned i = 0; i < size; i++)
		v.push_back(start + static_cast<int>(i) * step);
	std::random_shuffle(v.begin(), v.end());
	return v;
}

static void	testSubject() {
	title("Subject test");
	Span sp = Span(5);

	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	check("shortestSpan", sp.shortestSpan(), 2);
	check("longestSpan", sp.longestSpan(), 14);
}

static void	testExceptions() {
	title("Exceptions");

	Span empty(10);
	check("shortestSpan on empty", trySpan(empty, &Span::shortestSpan), NOT_ENOUGH);
	check("longestSpan on empty", trySpan(empty, &Span::longestSpan), NOT_ENOUGH);

	Span one(10);
	one.addNumber(42);
	check("shortestSpan with 1 element", trySpan(one, &Span::shortestSpan), NOT_ENOUGH);
	check("longestSpan with 1 element", trySpan(one, &Span::longestSpan), NOT_ENOUGH);

	Span zero(0);
	check("addNumber on Span(0)", tryAdd(zero, 1), LIMIT_REACHED);

	Span full(3);
	full.addNumber(1);
	full.addNumber(2);
	check("addNumber on last free slot", tryAdd(full, 3), "added");
	check("addNumber on full Span", tryAdd(full, 4), LIMIT_REACHED);
	check("longestSpan unchanged after failed addNumber", full.longestSpan(), 2);
}

static void	testEdgeValues() {
	title("Edge values");

	Span two(2);
	two.addNumber(5);
	two.addNumber(5);
	check("duplicates -> shortestSpan", two.shortestSpan(), 0);
	check("duplicates -> longestSpan", two.longestSpan(), 0);

	Span neg(4);
	neg.addNumber(-10);
	neg.addNumber(-3);
	neg.addNumber(-20);
	neg.addNumber(7);
	check("negatives -> shortestSpan", neg.shortestSpan(), 7);
	check("negatives -> longestSpan", neg.longestSpan(), 27);

	Span unsorted(5);
	unsorted.addNumber(100);
	unsorted.addNumber(1);
	unsorted.addNumber(50);
	unsorted.addNumber(52);
	unsorted.addNumber(-100);
	check("unsorted input -> shortestSpan", unsorted.shortestSpan(), 2);
	check("unsorted input -> longestSpan", unsorted.longestSpan(), 200);

	Span big(2);
	big.addNumber(0);
	big.addNumber(2147483647);
	check("0 and INT_MAX -> longestSpan", big.longestSpan(), 2147483647);

	// calling the spans must not reorder / modify the stored data
	Span order(3);
	order.addNumber(30);
	order.addNumber(10);
	order.addNumber(20);
	order.shortestSpan();
	order.longestSpan();
	check("repeated calls give the same result: shortestSpan", order.shortestSpan(), 10);
	check("repeated calls give the same result: longestSpan", order.longestSpan(), 20);
}

static void	testRange() {
	title("addMoreNumbers (range)");

	std::vector<int> v;
	for (int i = 0; i < 10; i++)
		v.push_back(i * 3);

	Span exact(10);
	exact.addMoreNumbers(v.begin(), v.end());
	check("range fills Span exactly: shortestSpan", exact.shortestSpan(), 3);
	check("range fills Span exactly: longestSpan", exact.longestSpan(), 27);
	check("addNumber after full range", tryAdd(exact, 1), LIMIT_REACHED);

	Span tooSmall(5);
	tooSmall.addNumber(1000);
	check("range too big", tryAddRange(tooSmall, v), LIMIT_REACHED);
	check("still 1 element after range too big", trySpan(tooSmall, &Span::shortestSpan), NOT_ENOUGH);

	Span emptyRange(5);
	emptyRange.addMoreNumbers(v.begin(), v.begin());
	check("empty range adds nothing", trySpan(emptyRange, &Span::longestSpan), NOT_ENOUGH);

	Span mixed(12);
	mixed.addNumber(-1);
	mixed.addMoreNumbers(v.begin(), v.end());
	mixed.addNumber(100);
	check("mix of addNumber and addMoreNumbers: shortestSpan", mixed.shortestSpan(), 1);
	check("mix of addNumber and addMoreNumbers: longestSpan", mixed.longestSpan(), 101);

	Span partial(3);
	partial.addMoreNumbers(v.begin() + 2, v.begin() + 5);	// 6, 9, 12
	check("sub-range of a vector: shortestSpan", partial.shortestSpan(), 3);
	check("sub-range of a vector: longestSpan", partial.longestSpan(), 6);
}

static void	testCopy() {
	title("Copy constructor / assignment");

	Span a(5);
	a.addNumber(1);
	a.addNumber(10);

	Span b(a);
	b.addNumber(11);
	check("copy is deep (original unchanged)", a.shortestSpan(), 9);
	check("copy has its own data", b.shortestSpan(), 1);

	Span c(1);
	c = a;
	c.addNumber(4);	// capacity copied too (5), so this must not throw
	check("assignment copies capacity and data deeply: shortestSpan", c.shortestSpan(), 3);
	check("assignment copies capacity and data deeply: original shortestSpan", a.shortestSpan(), 9);

	Span d(2);
	d.addNumber(1);
	d.addNumber(2);
	Span e(d);
	check("copy keeps the limit", tryAdd(e, 3), LIMIT_REACHED);

	Span &alias = a;
	a = alias;
	check("self-assignment is safe", a.shortestSpan(), 9);
}

static void	testRandomSmall() {
	title("Random small shuffled sets (500 sets)");
	int good = 0;
	for (int t = 0; t < 500; t++) {
		unsigned size = 2 + std::rand() % 50;
		int step = 1 + std::rand() % 1000;
		int start = std::rand() % 2000001 - 1000000;
		std::vector<int> v = shuffledSequence(size, start, step);
		Span sp(size);
		sp.addMoreNumbers(v.begin(), v.end());
		if (sp.shortestSpan() == step
			&& sp.longestSpan() == static_cast<int>(size - 1) * step)
			good++;
	}
	check("random sets with the right spans", good, 500);
}

static void	testBig(unsigned size) {
	title("addMoreNumbers with big set");
	std::cout << size << " numbers" << std::endl;

	int step = 2;
	std::vector<int> v = shuffledSequence(size, -static_cast<int>(size), step);

	Span sp(size);
	clock_t start = clock();
	sp.addMoreNumbers(v.begin(), v.end());
	int s = sp.shortestSpan();
	int l = sp.longestSpan();
	double ms = 1000.0 * (clock() - start) / CLOCKS_PER_SEC;

	std::cout << "time: " << ms << " ms" << std::endl;
	check("shortestSpan", s, step);
	check("longestSpan", l, static_cast<int>(size - 1) * step);
	check("addNumber on full big Span", tryAdd(sp, 0), LIMIT_REACHED);
}

static void	testBigWithAddNumber() {
	title("10000 numbers with addNumber one by one");
	std::vector<int> v = shuffledSequence(10000, 0, 7);
	Span sp(10000);
	for (size_t i = 0; i < v.size(); i++)
		sp.addNumber(v[i]);
	check("shortestSpan", sp.shortestSpan(), 7);
	check("longestSpan", sp.longestSpan(), 9999 * 7);
}

int	main() {
	std::srand(std::time(NULL));

	testSubject();
	testExceptions();
	testEdgeValues();
	testRange();
	testCopy();
	testRandomSmall();
	testBigWithAddNumber();
	testBig(10000);
	testBig(100000);
	testBig(1000000);

	std::cout << std::endl << LAVENDER << "===== Summary =====" << RESET << std::endl;
	std::cout << MINT << "Passed: " << g_passed << RESET << "  "
			  << (g_failed ? PINK : MINT) << "Failed: " << g_failed << RESET << std::endl;
	return g_failed != 0;
}
