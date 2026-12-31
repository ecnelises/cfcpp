/* cf-test
purpose = "Deduce the complete member pointer as an array element under a reference."
clauses = ["dcl.mptr", "dcl.array", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int get(T X<T>::*(&a)[2]) {
  return 42;
}
int main() {
  int Box<int>::*arr[] = {&Box<int>::value, nullptr};
  return get(arr);
}
