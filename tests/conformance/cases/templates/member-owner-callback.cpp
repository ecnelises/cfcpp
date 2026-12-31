/* cf-test
purpose = "Deduce a template name from the type of a callback parameter."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
int accept(int Box<int>::*) { return 42; }
template<template<class> class X, class T> int choose(int (*fn)(T X<T>::*)) {
  return fn(&X<T>::value);
}
int main() { return choose(&accept); }
