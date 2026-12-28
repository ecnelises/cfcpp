/* cf-test
purpose = "Parse a member template template parameter without losing an outer pack."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... U> struct A {
  template<template<class...> class C, class... V> int test(V... v) {
    int n[] = {((sizeof(U) + sizeof(V)) + ... + 30)};
    return n[0];
  }
};
template<class... U> struct B {};
int main() { return A<int, short>{}.test<B>(1, short()); }
