/* cf-test
purpose = "Pass class templates to an overloaded template template pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct", "temp.arg.template"]
mode = "run"
result = 42
*/
template<class> struct X {};
template<class> struct Y {};
template<template<class> class... TT> int pick() { return 40 + sizeof...(TT); }
template<int... N> int pick() { return (N + ... + 0); }
int main() { return pick<X, Y>(); }
