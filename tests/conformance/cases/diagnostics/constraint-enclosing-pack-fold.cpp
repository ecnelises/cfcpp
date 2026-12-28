/* cf-test
purpose = "A fold over the enclosing concept pack makes the associated constraints ineligible for subsumption."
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
  return X<A, B>::f(0); // cf-fail
}
