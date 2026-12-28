/* cf-test
purpose = "A requires-expression enclosing a dependent concept-id is a single atomic constraint."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<class T, template<class> concept C>
concept Test = requires { requires C<T>; };
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires Test<T, P>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires(Test<T, P> && true)
  {
    return 42;
  }
};
int main() { return X<A, B>::f(0); }
