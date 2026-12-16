#ifndef DATA_HPP
# define DATA_HPP

# include <string>
# include <stdint.h>

typedef struct Data
{
	uint32_t	id;
	std::string	sender;
	std::string	message;

} Data;


#endif