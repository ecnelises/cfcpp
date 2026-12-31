/* cf-test
purpose = "Reject inconsistent template deductions across the elements of a parameter pack."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {
  T value;
};
namespace lib {
template<class> struct C {
  int value;
};
} // namespace lib
template<template<class> class X, class... T> int get(T X<T>::*...p) {
  return 42;
}
int main() { return get(&Box<int>::value, &lib::C<int>::value); } // cf-fail
