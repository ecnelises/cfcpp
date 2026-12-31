/* cf-test
purpose = "Prefer a fixed template over a deduced one in a member pointer."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int choose(T X<T>::*) { return 1; }
template<class T> int choose(T Box<T>::*) { return 42; }
int main() { return choose(&Box<int>::value); }
