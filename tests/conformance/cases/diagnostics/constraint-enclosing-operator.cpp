/* cf-test
purpose = "An ordinary call operator with a concept-dependent conjunction stays unordered."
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
  int operator()(int v)
    requires A<int>
  {
    return 1;
  }
  int operator()(int v)
    requires(A<int> && Q<int>)
  {
    return 42;
  }
};
int main() {
  return X<A, B>{}(0); // cf-fail
}
