/* cf-test
purpose = "Ordinary dependent types retain named refinement for a const member function template."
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
  template<class T>
  int f(T v) const
    requires A<T>
  {
    return 1;
  }
  template<class T>
  int f(T v) const
    requires B<T>
  {
    return 42;
  }
};
int main() { return X<A, B>{}.f(0); }
