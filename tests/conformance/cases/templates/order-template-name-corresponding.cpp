/* cf-test
purpose = "Compare constraints on corresponding applications after renaming."
clauses = ["temp.deduct.partial", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<class T>
concept Good = sizeof(T) > 0;
template<template<class> class X, class T>
  requires Good<T>
int pick(X<T>) {
  return 1;
}
template<template<class> class Y, class U>
  requires(Good<U> && true)
int pick(Y<U>) {
  return 42;
}
int main() { return pick(A<int>{}); }
