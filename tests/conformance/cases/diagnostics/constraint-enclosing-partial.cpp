/* cf-test
purpose = "Use the concept parameter bindings of the selected class partial specialization."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.concept"]
years = [26]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T>
concept B = A<T> && sizeof(T) < 9;
template<class T, template<class> concept C>
concept Via = C<T>;
template<template<class> concept F, template<class> concept G, class U>
struct X;
template<template<class> concept P, template<class> concept Q, class U>
struct X<P, Q, U *> {
  template<class T>
  static int f(T v)
    requires Via<T, P>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires Via<T, Q>
  {
    return 42;
  }
};
int main() {
  return X<A, B, int *>::f(0); // cf-fail
}
