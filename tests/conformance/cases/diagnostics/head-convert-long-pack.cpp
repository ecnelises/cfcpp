/* cf-test
purpose = "Reject a requested long pack against a fixed int parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.template"
*/
template<int> struct Given {
  static constexpr int value = 42;
};
template<template<long...> class P> struct Take {
  static constexpr int value = 42;
};
int main() { return Take<Given>::value; } // cf-fail
