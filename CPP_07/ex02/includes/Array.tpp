template<typename T>
Array<T>::Array() {
	_elements = new T[0]();
	_size = 0;
}

template<typename T>
Array<T>::Array(unsigned n) {
	_elements = new T[n]();
	_size = n;
}

template<typename T>
Array<T>::Array(const Array& other) {
	_size = other._size;
	_elements = new T[_size];
	for (unsigned i = 0; i < _size; i++)
		_elements[i] = other._elements[i];
}

template<typename T>
Array<T>	&Array<T>::operator=(const Array& other) {
	if (this != &other) {
		delete[] _elements;
		_size = other._size;
		_elements = new T[_size];
		for (unsigned i = 0; i < _size; i++)
			_elements[i] = other._elements[i];
	}
	return *this;
}

template<typename T>
Array<T>::~Array() {
	delete[] _elements;
}

template<typename T>
const char	*Array<T>::IdOutOfBoundsException::what() const throw() {
	return ("Attempted id is out of bounds.");
}

template<typename T>
unsigned	Array<T>::size() const {
	return _size;
}

template<typename T>
const T	Array<T>::operator[](int id) const {
	if (id < 0 || (unsigned)id >= _size)
		throw IdOutOfBoundsException();
	return _elements[id];
}


template<typename T>
T	&Array<T>::operator[](int id) {
	if (id < 0 || (unsigned)id >= _size)
		throw IdOutOfBoundsException();
	return _elements[id];
}

