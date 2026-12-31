/* cf-test
purpose = "Prefer a member pointer with a correlated member and class type."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<class M, class T> int choose(M T::*) { return 1; }
template<template<class> class X, class T> int choose(T X<T>::*) { return 42; }
int main() { return choose(&Box<int>::value); }
