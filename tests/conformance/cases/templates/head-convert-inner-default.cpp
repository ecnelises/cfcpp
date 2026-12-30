/* cf-test
purpose = "Form an omitted value from the preceding type parameter."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<class T, int N = 1> struct X {
  static constexpr int value = N;
};
template<template<class T, T N = T(42)> class C> using A = C<long>;
int main() { return A<X>::value; }
