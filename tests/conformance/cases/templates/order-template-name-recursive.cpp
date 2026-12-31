/* cf-test
purpose = "Recognize one template used at two different depths in a single parameter."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class X, template<class> class Y, class T>
int pick(X<Y<T>>) {
  return 1;
}
template<template<class> class X, class T> int pick(X<X<T>>) { return 42; }
int main() { return pick(A<A<int>>{}); }
