/* cf-test
purpose = "Rank a class partial specialization using two member pointers with a common class template."
clauses = ["temp.deduct.partial", "temp.spec.partial.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.deduct.partial", "temp.class.order"]
*/
template<class T> struct Box {};
template<class...> struct Select {
  static constexpr int value = 0;
};
template<template<class> class X, class T, template<class> class Y, class U>
struct Select<T X<T>::*, U Y<U>::*> {
  static constexpr int value = 1;
};
template<template<class> class X, class T, class U>
struct Select<T X<T>::*, U X<U>::*> {
  static constexpr int value = 42;
};
int main() { return Select<int Box<int>::*, long Box<long>::*>::value; }
