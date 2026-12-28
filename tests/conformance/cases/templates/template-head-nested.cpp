/* cf-test
purpose = "Use defaults local to the template template parameter of the defining declaration."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "run"
result = 42
*/
template<template<class T, class U = int> class C> struct A;
template<template<typename X, typename Y = long> class F> struct A {
  F<int> x;
};
template<class T, class U> struct Pair { T value; };
int main() { A<Pair> a{{42}}; return a.x.value; }
