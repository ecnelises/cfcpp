/* cf-test
purpose = "An enclosing concept in a conjunction cannot decide which copy constructor is eligible."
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
  X() = default;
  X(const X &)
    requires A<int>
  {
    result = 1;
  }
  X(const X &)
    requires(A<int> && Q<int>)
  {
    result = 42;
  }
};
int main() {
  X<A, B> x;
  return X<A, B>(x).result; // cf-fail
}
