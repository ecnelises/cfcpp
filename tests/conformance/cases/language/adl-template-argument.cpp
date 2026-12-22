/* cf-test
purpose = "A template template argument contributes the namespace of its template."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace data { template<class T> struct N {}; }
template<template<class> class C> struct Box {};
namespace data { int read(Box<N>) { return 42; } }
int main() { return read(Box<data::N>{}); }
