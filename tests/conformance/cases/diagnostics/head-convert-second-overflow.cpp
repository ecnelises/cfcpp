/* cf-test
purpose = "Check narrowing of the second parameter even when the first value fits."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<unsigned A, long B> struct X {};
template<template<int, short> class C> struct Apply {
  using type = C<20, 40000>; // cf-fail
};
int main() { return sizeof(typename Apply<X>::type); }
