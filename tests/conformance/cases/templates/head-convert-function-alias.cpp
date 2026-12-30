/* cf-test
purpose = "Preserve function adjustment when the type is named by an alias."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
using Fn = int(int);
int f(int x) { return x + 1; }
template<Fn *F> struct Apply {
  static int run() { return F(41); }
};
template<template<Fn> class T> using A = T<f>;
int main() { return A<Apply>::run(); }
