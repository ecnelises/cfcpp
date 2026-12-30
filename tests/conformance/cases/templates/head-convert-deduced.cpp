/* cf-test
purpose = "Deduce the supplied template from a specialization with a fixed value."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
template<int> struct Given {};
template<template<long> class F> int g(F<42>) { return 42; }
int main() { return g(Given<42>{}); }
