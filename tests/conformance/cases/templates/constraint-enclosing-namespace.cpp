/* cf-test
purpose = "Qualified concepts participate in ordinary refinement even if the last identifier is a parameter name."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
namespace ns {
template<class T>
concept P = A<T>;
template<class T>
concept Q = P<T> && true;
} // namespace ns
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires ns::P<T>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires ns::Q<T>
  {
    return 42;
  }
};
int main() { return X<A, B>::f(0); }
