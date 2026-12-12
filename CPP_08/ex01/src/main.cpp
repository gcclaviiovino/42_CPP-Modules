#include "Span.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

#define MINT		"\033[38;5;121m"
#define PINK		"\033[38;5;218m"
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
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;
	check(sp.shortestSpan() == 2, "shortestSpan == 2");
	check(sp.longestSpan() == 14, "longestSpan == 14");
}

static void	testExceptions() {
	title("Exceptions");

	Span empty(10);
	try { empty.shortestSpan(); check(false, "shortestSpan on empty throws"); }
	catch (Span::NotEnoughElementsException &e) { check(true, std::string("shortestSpan on empty throws: ") + e.what()); }

	try { empty.longestSpan(); check(false, "longestSpan on empty throws"); }
	catch (Span::NotEnoughElementsException &e) { check(true, std::string("longestSpan on empty throws: ") + e.what()); }

	Span one(10);
	one.addNumber(42);
	try { one.shortestSpan(); check(false, "shortestSpan with 1 element throws"); }
	catch (Span::NotEnoughElementsException &) { check(true, "shortestSpan with 1 element throws"); }

	try { one.longestSpan(); check(false, "longestSpan with 1 element throws"); }
	catch (Span::NotEnoughElementsException &) { check(true, "longestSpan with 1 element throws"); }

	Span zero(0);
	try { zero.addNumber(1); check(false, "addNumber on Span(0) throws"); }
	catch (Span::LimitReachedException &e) { check(true, std::string("addNumber on Span(0) throws: ") + e.what()); }

	Span full(3);
	full.addNumber(1);
	full.addNumber(2);
	full.addNumber(3);
	try { full.addNumber(4); check(false, "addNumber on full Span throws"); }
	catch (Span::LimitReachedException &) { check(true, "addNumber on full Span throws"); }
	check(full.longestSpan() == 2, "Span unchanged after failed addNumber");

	// catchable as std::exception too
	try { full.addNumber(5); check(false, "catchable as std::exception"); }
	catch (std::exception &) { check(true, "catchable as std::exception"); }
}

static void	testEdgeValues() {
	title("Edge values");

	Span two(2);
	two.addNumber(5);
	two.addNumber(5);
	check(two.shortestSpan() == 0, "duplicates -> shortestSpan == 0");
	check(two.longestSpan() == 0, "duplicates -> longestSpan == 0");

	Span neg(4);
	neg.addNumber(-10);
	neg.addNumber(-3);
	neg.addNumber(-20);
	neg.addNumber(7);
	check(neg.shortestSpan() == 7, "negatives -> shortestSpan == 7");
	check(neg.longestSpan() == 27, "negatives -> longestSpan == 27");

	Span unsorted(5);
	unsorted.addNumber(100);
	unsorted.addNumber(1);
	unsorted.addNumber(50);
	unsorted.addNumber(52);
	unsorted.addNumber(-100);
	check(unsorted.shortestSpan() == 2, "unsorted input -> shortestSpan == 2");
	check(unsorted.longestSpan() == 200, "unsorted input -> longestSpan == 200");

	Span big(2);
	big.addNumber(0);
	big.addNumber(2147483647);
	check(big.longestSpan() == 2147483647, "0 and INT_MAX -> longestSpan == INT_MAX");

	// calling the spans must not reorder / modify the stored data
	Span order(3);
	order.addNumber(30);
	order.addNumber(10);
	order.addNumber(20);
	order.shortestSpan();
	order.longestSpan();
	check(order.shortestSpan() == 10 && order.longestSpan() == 20, "repeated calls give the same result");
}

static void	testRange() {
	title("addMoreNumbers (range)");

	std::vector<int> v;
	for (int i = 0; i < 10; i++)
		v.push_back(i * 3);

	Span exact(10);
	exact.addMoreNumbers(v.begin(), v.end());
	check(exact.shortestSpan() == 3 && exact.longestSpan() == 27, "range fills Span exactly");
	try { exact.addNumber(1); check(false, "addNumber after full range throws"); }
	catch (Span::LimitReachedException &) { check(true, "addNumber after full range throws"); }

	Span tooSmall(5);
	tooSmall.addNumber(1000);
	try { tooSmall.addMoreNumbers(v.begin(), v.end()); check(false, "range too big throws"); }
	catch (Span::LimitReachedException &) { check(true, "range too big throws"); }
	try { tooSmall.shortestSpan(); check(false, "Span untouched after range too big"); }
	catch (Span::NotEnoughElementsException &) { check(true, "Span untouched after range too big (still 1 element)"); }

	Span emptyRange(5);
	emptyRange.addMoreNumbers(v.begin(), v.begin());
	try { emptyRange.longestSpan(); check(false, "empty range adds nothing"); }
	catch (Span::NotEnoughElementsException &) { check(true, "empty range adds nothing"); }

	Span mixed(12);
	mixed.addNumber(-1);
	mixed.addMoreNumbers(v.begin(), v.end());
	mixed.addNumber(100);
	check(mixed.shortestSpan() == 1 && mixed.longestSpan() == 101, "mix of addNumber and addMoreNumbers");

	Span partial(3);
	partial.addMoreNumbers(v.begin() + 2, v.begin() + 5);	// 6, 9, 12
	check(partial.shortestSpan() == 3 && partial.longestSpan() == 6, "sub-range of a vector");
}

static void	testCopy() {
	title("Copy constructor / assignment");

	Span a(5);
	a.addNumber(1);
	a.addNumber(10);

	Span b(a);
	b.addNumber(11);
	check(a.shortestSpan() == 9, "copy is deep (original unchanged)");
	check(b.shortestSpan() == 1, "copy has its own data");

	Span c(1);
	c = a;
	c.addNumber(4);	// capacity copied too (5), so this must not throw
	check(c.shortestSpan() == 3 && a.shortestSpan() == 9, "assignment copies capacity and data deeply");

	Span d(2);
	d.addNumber(1);
	d.addNumber(2);
	Span e(d);
	try { e.addNumber(3); check(false, "copy keeps the limit"); }
	catch (Span::LimitReachedException &) { check(true, "copy keeps the limit"); }

	a = a;
	check(a.shortestSpan() == 9, "self-assignment is safe");
}

static void	testRandomSmall() {
	title("Random small shuffled sets (500 sets)");
	bool ok = true;
	for (int t = 0; t < 500 && ok; t++) {
		unsigned size = 2 + std::rand() % 50;
		int step = 1 + std::rand() % 1000;
		int start = std::rand() % 2000001 - 1000000;
		std::vector<int> v = shuffledSequence(size, start, step);
		Span sp(size);
		sp.addMoreNumbers(v.begin(), v.end());
		if (sp.shortestSpan() != step
			|| sp.longestSpan() != static_cast<int>(size - 1) * step) {
			ok = false;
			std::cout << "mismatch on set of size " << size << std::endl;
		}
	}
	check(ok, "500 random sets give the expected spans");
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

	std::cout << "shortest: " << s << "  longest: " << l << "  (" << ms << " ms)" << std::endl;
	check(s == step, "shortestSpan == step");
	check(l == static_cast<int>(size - 1) * step, "longestSpan == (size - 1) * step");
	try { sp.addNumber(0); check(false, "full big Span throws on addNumber"); }
	catch (Span::LimitReachedException &) { check(true, "full big Span throws on addNumber"); }
}

static void	testBigWithAddNumber() {
	title("10000 numbers with addNumber one by one");
	std::vector<int> v = shuffledSequence(10000, 0, 7);
	Span sp(10000);
	for (size_t i = 0; i < v.size(); i++)
		sp.addNumber(v[i]);
	check(sp.shortestSpan() == 7, "shortestSpan == 7");
	check(sp.longestSpan() == 9999 * 7, "longestSpan == 9999 * 7");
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

	std::cout << std::endl << "Passed: " << MINT << g_passed << RESET
		<< "  Failed: " << (g_failed ? PINK : MINT) << g_failed << RESET << std::endl;
	return g_failed != 0;
}
