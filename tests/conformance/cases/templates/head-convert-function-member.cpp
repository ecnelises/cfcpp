/* cf-test
purpose = "Use an adjusted function in the type of a nested member."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
template<int (*F)(int)> struct Apply {
  static int call() { return F(41); }
};
int inc(int n) { return n + 1; }
template<template<int F(int)> class T> struct Holder {
  using type = T<inc>;
};
int main() { return Holder<Apply>::type::call(); }
