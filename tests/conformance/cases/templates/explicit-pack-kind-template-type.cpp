/* cf-test
purpose = "Scalar types cannot supply a template template parameter pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct", "temp.arg.template"]
mode = "run"
result = 42
*/
template<template<class> class... TT> int pick() { return 1; }
template<class... T> int pick() { return 40 + sizeof...(T); }
int main() { return pick<int, short>(); }
