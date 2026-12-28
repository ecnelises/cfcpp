/* cf-test
purpose = "An enclosing concept parameter in a conjunction makes the entire trailing constraint ineligible."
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
  template<class T>
  static int f(T v)
    requires A<T>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires(A<T> && P<T>)
  {
    return 42;
  }
};
int main() {
  return X<A, B>::f(0); // cf-fail
}
