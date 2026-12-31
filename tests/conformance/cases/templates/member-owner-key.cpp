/* cf-test
purpose = "Match a member pointer inside a non-pointer template argument."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {};
template<class> struct Key {};
template<template<class> class X, class T> int choose(Key<T X<T>::*>) {
  return 42;
}
int main() { return choose(Key<int Box<int>::*>{}); }
