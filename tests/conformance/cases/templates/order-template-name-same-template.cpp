/* cf-test
purpose = "Reuse one template at two positions with different type arguments."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class X, template<class> class Y, class T, class U>
int pick(X<T>, Y<U>) {
  return 1;
}
template<template<class> class X, class T, class U> int pick(X<T>, X<U>) {
  return 42;
}
int main() { return pick(A<int>{}, A<long>{}); }
