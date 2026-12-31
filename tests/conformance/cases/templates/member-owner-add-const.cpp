/* cf-test
purpose = "Allow qualification conversion of the member type during call deduction."
clauses = ["dcl.mptr", "conv.qual", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int get(const T X<T>::*p) {
  return X<T>{42}.*p;
}
int main() { return get(&Box<int>::value); }
