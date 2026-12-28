/* cf-test
purpose = "Forwarding the class concept pack to a named fold retains the symbolic pack."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<class T, template<class> concept... Cs>
concept Group = (Cs<T> && ...);
template<template<class> concept... P> struct X {
  template<class T>
    requires A<T>
  static int f(T v) {
    return 1;
  }
  template<class T>
    requires(A<T> && Group<T, P...>)
  static int f(T v) {
    return 42;
  }
};
int main() {
  return X<A, B>::f(0); // cf-fail
}
