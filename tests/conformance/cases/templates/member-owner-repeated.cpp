/* cf-test
purpose = "Reuse one template with different argument types in two member pointers."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
  int constant;
};
template<template<class> class X, class T>
int choose(int X<int>::*, int X<T>::*) {
  return 42;
}
int main() { return choose(&Box<int>::value, &Box<char>::constant); }
