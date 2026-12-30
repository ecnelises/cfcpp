/* cf-test
purpose = "Reject a signed parameter pack against a fixed unsigned parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.template"
*/
template<unsigned> struct Given {
  static constexpr int value = 42;
};
template<template<int...> class P> struct Take {
  static constexpr int value = 42;
};
int main() { return Take<Given>::value; } // cf-fail
