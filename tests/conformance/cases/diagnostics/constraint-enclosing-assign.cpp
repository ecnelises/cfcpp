/* cf-test
purpose = "An enclosing concept in a conjunction cannot decide which copy assignment is eligible."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<template<class> concept P, template<class> concept Q> struct X {
  int result;
  X &operator=(const X &)
    requires A<int>
  {
    result = 1;
    return *this;
  }
  X &operator=(const X &)
    requires(A<int> && Q<int>)
  {
    result = 42;
    return *this;
  }
};
int main() {
  X<A, B> x, y;
  x = y; // cf-fail
  return x.result;
}
