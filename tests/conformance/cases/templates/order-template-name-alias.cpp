/* cf-test
purpose = "Compare the underlying applications of an alias template."
clauses = ["temp.deduct.partial", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> struct A {};
template<template<class> class F, class T> using Via = F<T>;
template<template<class> class X, template<class> class Y, class T, class U>
int pick(X<T>, Y<U>) {
  return 1;
}
template<template<class> class X, class T, class U>
int pick(Via<X, T>, Via<X, U>) {
  return 42;
}
int main() { return pick(A<int>{}, A<long>{}); }
