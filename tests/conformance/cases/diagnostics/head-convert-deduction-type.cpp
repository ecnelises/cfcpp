/* cf-test
purpose = "Require the deduced value type to agree when the value itself is deduced."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int> struct Given {};
template<template<long> class F, long N> int g(F<N>) { return int(N); }
int main() { return g(Given<42>{}); } // cf-fail
