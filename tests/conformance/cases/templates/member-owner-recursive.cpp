/* cf-test
purpose = "Match two uses of a template at different depths in the owning class."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int choose(X<T> X<X<T>>::*) {
  return 42;
}
int main() { return choose(&Box<Box<int>>::value); }
