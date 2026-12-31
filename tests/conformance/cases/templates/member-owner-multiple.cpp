/* cf-test
purpose = "Match the outermost class first when a data member is itself a member pointer."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {};
template<template<class> class X, class T> int choose(int X<T>::*X<int>::*) {
  return 42;
}
int main() {
  int Box<char>::*Box<int>::*p = nullptr;
  return choose(p);
}
