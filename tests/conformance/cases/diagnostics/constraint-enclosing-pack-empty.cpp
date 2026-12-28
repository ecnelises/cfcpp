/* cf-test
purpose = "An empty argument list does not remove the symbolic pack from the fold during ordering."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<template<class> concept... P> struct X {
  template<class T>
  static int f(T v)
    requires A<T>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires(A<T> && (P<T> && ...))
  {
    return 42;
  }
};
int main() {
  return X<>::f(0); // cf-fail
}
