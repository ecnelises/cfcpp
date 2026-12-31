/* cf-test
purpose = "Require both the template and the type argument to agree when ordering overloads."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class X, class T, class U> int pick(X<T>, X<U>) {
  return 1;
}
template<template<class> class X, class T> int pick(X<T>, X<T>) { return 42; }
int main() { return pick(A<int>{}, A<int>{}); }
