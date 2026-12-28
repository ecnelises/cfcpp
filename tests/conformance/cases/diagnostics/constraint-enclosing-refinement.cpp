/* cf-test
purpose = "An unrelated named refinement and a forwarded dependent constraint lack a common atomic constraint."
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
template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
    requires Via<T, P>
  static int f(T v) {
    return 1;
  }
  template<class T>
    requires B<T>
  static int f(T v) {
    return 42;
  }
};
int main() {
  return X<A, B>::f(0); // cf-fail
}
