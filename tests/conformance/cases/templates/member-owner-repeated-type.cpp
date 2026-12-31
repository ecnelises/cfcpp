/* cf-test
purpose = "Prefer a member type repeated in the class template argument."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T, class M> int choose(M X<T>::*) {
  return 1;
}
template<template<class> class X, class T> int choose(T X<T>::*) { return 42; }
int main() { return choose(&Box<int>::value); }
