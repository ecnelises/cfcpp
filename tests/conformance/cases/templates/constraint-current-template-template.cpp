/* cf-test
purpose = "Form the injected specialization with an enclosing template template parameter."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class> struct Box {};
template<template<class> class F, class T> struct X {
  int f() const
    requires A<X>
  {
    return 1;
  }
  int f() const
    requires(A<X<F, T>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<Box, int>;
  return Instance{}.f();
}
