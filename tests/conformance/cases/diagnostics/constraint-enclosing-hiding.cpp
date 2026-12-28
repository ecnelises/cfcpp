/* cf-test
purpose = "An enclosing parameter hides a namespace concept when forming the normal form of an unqualified use."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<class T>
concept P = A<T>;
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires P<T>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires(P<T> && true)
  {
    return 42;
  }
};
int main() {
  return X<A, B>::f(0); // cf-fail
}
