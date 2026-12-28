/* cf-test
purpose = "A concept parameter supplied by a dependent default remains ineligible for subsumption."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<class T, template<class> concept C, template<class> concept F = C>
concept Def = F<T>;
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires Def<T, P>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires Def<T, Q>
  {
    return 42;
  }
};
int main() {
  return X<A, B>::f(0); // cf-fail
}
