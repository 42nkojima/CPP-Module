#include <exception>
#include <iostream>
#include <string>

#include "Array.hpp"

template <typename T>
static void printArray(const Array<T>& array) {
  std::cout << "[";
  for (unsigned int i = 0; i < array.size(); ++i) {
    if (i > 0) {
      std::cout << ", ";
    }
    std::cout << array[i];
  }
  std::cout << "] size=" << array.size() << std::endl;
}

static void tryAccess(const Array<int>& array, unsigned int index) {
  try {
    const int value = array[index];
    std::cout << "array[" << index << "] = " << value << std::endl;
  } catch (const std::exception& e) {
    std::cout << "array[" << index << "]: " << e.what() << std::endl;
  }
}

static void testNewIntTip() {
  std::cout << "--- new int() ---" << std::endl;

  int* a = new int();
  std::cout << "*a = " << *a << std::endl;
  delete a;
}

static void testEmpty() {
  std::cout << "--- empty ---" << std::endl;

  Array<int> empty;
  printArray(empty);
  tryAccess(empty, 0);
}

static void testDefaultInitialized() {
  std::cout << "--- default initialized ---" << std::endl;

  Array<int> numbers(5);
  printArray(numbers);

  Array<std::string> words(3);
  printArray(words);
}

static void testReadWrite() {
  std::cout << "--- read and write ---" << std::endl;

  Array<int> numbers(5);
  for (unsigned int i = 0; i < numbers.size(); ++i) {
    numbers[i] = static_cast<int>(i) * 10;
  }
  printArray(numbers);
}

static void testCopy() {
  std::cout << "--- copy constructor ---" << std::endl;

  Array<int> original(3);
  original[0] = 1;
  original[1] = 2;
  original[2] = 3;

  Array<int> copy(original);
  copy[0] = 100;
  original[2] = 300;

  std::cout << "original: ";
  printArray(original);
  std::cout << "copy:     ";
  printArray(copy);
}

static void testAssignment() {
  std::cout << "--- assignment ---" << std::endl;

  Array<std::string> original(2);
  original[0] = "hello";
  original[1] = "world";

  Array<std::string> assigned(5);
  assigned = original;
  assigned[0] = "bye";

  std::cout << "original: ";
  printArray(original);
  std::cout << "assigned: ";
  printArray(assigned);

  const Array<std::string>& same = assigned;
  assigned = same;
  std::cout << "self:     ";
  printArray(assigned);
}

static void testOutOfBounds() {
  std::cout << "--- out of bounds ---" << std::endl;

  Array<int> numbers(3);
  tryAccess(numbers, 2);
  tryAccess(numbers, 3);
  tryAccess(numbers, -1);
}

int main() {
  testNewIntTip();
  testEmpty();
  testDefaultInitialized();
  testReadWrite();
  testCopy();
  testAssignment();
  testOutOfBounds();
  return 0;
}
