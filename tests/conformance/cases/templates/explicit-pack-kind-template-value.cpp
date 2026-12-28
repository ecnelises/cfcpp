/* cf-test
purpose = "Reject a template template pack before binding an integer argument."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct", "temp.arg.template"]
mode = "run"
result = 42
*/
template<template<class> class... TT> int pick() { return 1; }
template<int... N> int pick() { return (N + ... + 0); }
int main() { return pick<17, 25>(); }
