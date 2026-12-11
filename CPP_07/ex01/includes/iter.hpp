#ifndef ITER_HPP
# define ITER_HPP

# include <stdio.h>
# include <iostream>

// T1: array element type
// T2: const/non-const type
template<typename T1, typename T2>
void iter(T1 *array, const size_t len, void (*f)(T2 &)) {
	if (!array)
		return ;
	for (size_t i = 0; i < len; i++)
		f(array[i]);
}

#endif