/* cf-test
purpose = "Retain a dependent template application in a qualified alias."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class> struct Box {};
template<template<class> class F, class T> struct X {
  using P = F<T>;
  int f() const
    requires A<typename X<F, T>::P>
  {
    return 1;
  }
  int f() const
    requires(A<F<T>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<Box, int>;
  return Instance{}.f();
}
