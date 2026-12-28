/* cf-test
purpose = "A non-template static member must retain its enclosing constraint scope."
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
  static int f(int v)
    requires A<int>
  {
    return 1;
  }
  static int f(int v)
    requires(A<int> && Q<int>)
  {
    return 42;
  }
};
int main() {
  return X<A, B>::f(0); // cf-fail
}
