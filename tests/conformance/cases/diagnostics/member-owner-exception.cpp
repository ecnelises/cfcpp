/* cf-test
purpose = "Reject deduction requiring a nonthrowing member function from a potentially throwing one."
clauses = ["dcl.mptr", "except.spec", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {
  T value;
  T read() const { return value; }
};
template<template<class> class X, class T>
int get(T (X<T>::*p)() const noexcept) {
  return 42;
}
int main() { return get(&Box<int>::read); } // cf-fail
