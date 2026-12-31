/* cf-test
purpose = "Keep a namespace-qualified template distinct from a deduced template."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
namespace lib {
template<class> struct List {};
} // namespace lib
template<template<class> class X, class T> int pick(X<T>) { return 1; }
template<class T> int pick(lib::List<T>) { return 42; }
int main() { return pick(lib::List<int>{}); }
