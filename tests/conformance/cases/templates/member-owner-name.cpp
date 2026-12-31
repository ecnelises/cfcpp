/* cf-test
purpose = "Deduce just the class template from the pointer owner."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X> int choose(int X<int>::*) { return 42; }
int main() { return choose(&Box<int>::value); }
