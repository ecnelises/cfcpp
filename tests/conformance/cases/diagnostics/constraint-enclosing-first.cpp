/* cf-test
purpose = "Forwarding the enclosing parameter in the first concept argument must preserve dependency."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<template<class> concept C, class T>
concept First = C<T>;
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires First<P, T>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires First<Q, T>
  {
    return 42;
  }
};
int main() {
  return X<A, B>::f(0); // cf-fail
}
