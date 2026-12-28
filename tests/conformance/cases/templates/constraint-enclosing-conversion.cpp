/* cf-test
purpose = "Refinement can order viable conversion functions that ignore both concept parameters."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<template<class> concept P, template<class> concept Q> struct X {
  operator int() const
    requires A<int>
  {
    return 1;
  }
  operator int() const
    requires B<int>
  {
    return 42;
  }
};
int main() { return X<A, B>{}; }
