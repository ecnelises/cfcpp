/* cf-test
purpose = "Satisfaction uses the actual class arguments to discard an unsatisfied candidate."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<class T>
concept Never = sizeof(T) == 0;
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
    requires P<T>
  static int f(T v) {
    return 1;
  }
  template<class T>
    requires Q<T>
  static int f(T v) {
    return 42;
  }
};
int main() { return X<Never, A>::f(0); }
