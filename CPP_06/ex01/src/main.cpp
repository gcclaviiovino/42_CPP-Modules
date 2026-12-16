#include "Serializer.hpp"
#include <fstream>


int	main() {
	Data	*test = new Data;

	test->id = 4;
	test->sender = "Mary";
	test->message = "Hello World";

	std::cout << "Id: " << test->id << std::endl;
	std::cout << "Sender: " << test->sender << std::endl;
	std::cout << "Message: " << test->message << std::endl;

	uintptr_t	serialized = Serializer::serialize(test);
	Data		*deserialized = Serializer::deserialize(serialized);

	std::cout << "Id: " << deserialized->id << std::endl;
	std::cout << "Sender: " << deserialized->sender << std::endl;
	std::cout << "Message: " << deserialized->message << std::endl;

	if (deserialized == test)
		std::cout << "OK: pointers are equal" << std::endl;
	else
		std::cout << "KO: pointers differ" << std::endl;
		
	delete test;
}