/* cf-test
purpose = "Reject class specializations that repeat different parts of the member pointer."
clauses = ["temp.deduct.partial", "temp.spec.partial.order"]
mode = "diagnose"
code = "E.template.ambiguous"
[cxx20]
clauses = ["temp.deduct.partial", "temp.class.order"]
*/
template<class T> struct Box {};
template<class...> struct Select {
  static constexpr int value = 0;
};
template<template<class> class X, class T, template<class> class Y>
struct Select<T X<T>::*, T Y<T>::*> {
  static constexpr int value = 1;
};
template<template<class> class X, class T, class U>
struct Select<T X<T>::*, U X<U>::*> {
  static constexpr int value = 42;
};
int main() { return Select<int Box<int>::*, int Box<int>::*>::value; } // cf-fail
