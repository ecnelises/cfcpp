/* cf-test
purpose = "A specialization of an enclosing template parameter remains dependent."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct R {};
template<template<class> class P> struct X {
  template<class V>
  int f(V v) const
    requires A<P<int>>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<R<int>> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<R>;
  return Y{}.f(0); // cf-fail
}
