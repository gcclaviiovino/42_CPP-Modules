#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
# include <ctime>

int	main() {
	std::srand(static_cast<unsigned int>(std::time(NULL)));
	Base	*random = generate();

	identify(random);
	identify(*random);

	Base	*tmp = generate();
	identify(tmp);
	identify(*tmp);

	delete random;
	delete tmp;
}