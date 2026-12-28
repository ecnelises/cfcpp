/* cf-test
purpose = "A leading scope resolution operator selects namespace concepts hidden by the class parameters."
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
concept P = A<T>;
template<class T>
concept Q = P<T> && true;
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires ::P<T>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires ::Q<T>
  {
    return 42;
  }
};
int main() { return X<A, B>::f(0); }
