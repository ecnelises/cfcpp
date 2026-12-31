/* cf-test
purpose = "Reuse the argument of two unrelated templates."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<class U> struct B {};
template<template<class> class X, template<class> class Y, class T, class U>
int pick(X<T>, Y<U>) {
  return 1;
}
template<template<class> class X, template<class> class Y, class T>
int pick(X<T>, Y<T>) {
  return 42;
}
int main() { return pick(A<int>{}, B<int>{}); }
