#ifndef ARRAY_TPP
#define ARRAY_TPP

#include <cstddef>

template <typename T>
const char* Array<T>::OutOfBoundsException::what() const throw() {
  return "Array: index out of bounds";
}

template <typename T>
Array<T>::Array() : elements_(NULL), size_(0) {}

template <typename T>
Array<T>::Array(unsigned int n) : elements_(new T[n]()), size_(n) {}

template <typename T>
Array<T>::Array(const Array& copy)
    : elements_(new T[copy.size_]()), size_(copy.size_) {
  try {
    for (unsigned int i = 0; i < size_; ++i) {
      elements_[i] = copy.elements_[i];
    }
  } catch (...) {
    delete[] elements_;
    throw;
  }
}

template <typename T>
Array<T>& Array<T>::operator=(const Array& copy) {
  if (this != &copy) {
    T* fresh = new T[copy.size_]();
    try {
      for (unsigned int i = 0; i < copy.size_; ++i) {
        fresh[i] = copy.elements_[i];
      }
    } catch (...) {
      delete[] fresh;
      throw;
    }
    delete[] elements_;
    elements_ = fresh;
    size_ = copy.size_;
  }
  return *this;
}

template <typename T>
Array<T>::~Array() {
  delete[] elements_;
}

template <typename T>
T& Array<T>::operator[](unsigned int index) {
  if (index >= size_) {
    throw OutOfBoundsException();
  }
  return elements_[index];
}

template <typename T>
const T& Array<T>::operator[](unsigned int index) const {
  if (index >= size_) {
    throw OutOfBoundsException();
  }
  return elements_[index];
}

template <typename T>
unsigned int Array<T>::size() const {
  return size_;
}

#endif
