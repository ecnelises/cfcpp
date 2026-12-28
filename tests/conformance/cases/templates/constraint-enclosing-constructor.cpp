/* cf-test
purpose = "Named concepts remain orderable on a constructor template of a class with concept parameters."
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
  int result;
  template<class T>
  X(T v)
    requires A<T>
  {
    result = 1;
  }
  template<class T>
  X(T v)
    requires B<T>
  {
    result = 42;
  }
};
int main() { return X<A, B>(1).result; }
