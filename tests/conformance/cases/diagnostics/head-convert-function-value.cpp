/* cf-test
purpose = "Require the actual function argument to match the adjusted type."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.type.conversion"
*/
template<int (*F)(int)> struct Apply {
  static int run() { return F(42); }
};
int f(short x) { return x; }
template<template<int F(int)> class T> using H = T<f>; // cf-fail
int main() { return H<Apply>::run(); }
