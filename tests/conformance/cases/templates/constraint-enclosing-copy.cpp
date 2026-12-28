/* cf-test
purpose = "Compare two viable copy constructors through the shared atom in a named refinement."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<template<class> concept P, template<class> concept Q> struct X {
  int result;
  X() = default;
  X(const X &)
    requires A<int>
  {
    result = 1;
  }
  X(const X &)
    requires B<int>
  {
    result = 42;
  }
};
int main() {
  X<A, B> x;
  return X<A, B>(x).result;
}
