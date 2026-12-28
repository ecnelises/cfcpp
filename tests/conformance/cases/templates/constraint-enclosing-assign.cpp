/* cf-test
purpose = "Rank copy assignment functions that use independent named concepts."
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
  X &operator=(const X &)
    requires A<int>
  {
    result = 1;
    return *this;
  }
  X &operator=(const X &)
    requires B<int>
  {
    result = 42;
    return *this;
  }
};
int main() {
  X<A, B> x, y;
  x = y;
  return x.result;
}
