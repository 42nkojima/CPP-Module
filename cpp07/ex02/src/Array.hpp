#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <exception>

template <typename T>
class Array {
 public:
  class OutOfBoundsException : public std::exception {
   public:
    virtual const char* what() const throw();
  };

  Array();
  explicit Array(unsigned int n);
  Array(const Array& copy);

  Array& operator=(const Array& copy);

  ~Array();

  T& operator[](unsigned int index);
  const T& operator[](unsigned int index) const;

  unsigned int size() const;

 private:
  T* elements_;
  unsigned int size_;
};

#include "Array.tpp"

#endif
