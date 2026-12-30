/* cf-test
purpose = "Apply an object address to a fixed pointer template through auto."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<const int *p> struct X {
  static int value() { return *p; }
};
int n = 42;
template<template<auto> class T> using A = T<&n>;
int main() { return A<X>::value(); }
