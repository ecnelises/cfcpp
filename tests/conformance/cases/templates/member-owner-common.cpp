/* cf-test
purpose = "Prefer a shared class template at two member pointer positions."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, template<class> class Y, class T, class U>
int choose(T X<T>::*, U Y<U>::*) {
  return 1;
}
template<template<class> class X, class T, class U>
int choose(T X<T>::*, U X<U>::*) {
  return 42;
}
int main() { return choose(&Box<int>::value, &Box<long>::value); }
