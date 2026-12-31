/* cf-test
purpose = "Prefer a more specialized pattern before comparing the constraints."
clauses = ["temp.deduct.partial", "temp.func.order"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<class T>
concept Good = sizeof(T) > 0;
template<template<class> class X, template<class> class Y, class T, class U>
  requires Good<T>
int pick(X<T>, Y<U>) {
  return 1;
}
template<template<class> class X, class T, class U> int pick(X<T>, X<U>) {
  return 42;
}
int main() { return pick(A<int>{}, A<long>{}); }
