/* cf-test
purpose = "Bind a volatile reference to the member pointer without changing its member type."
clauses = ["dcl.mptr", "conv.qual", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int get(T X<T>::*volatile &p) {
  return X<T>{42}.*p;
}
int main() {
  auto m = &Box<int>::value;
  return get(m);
}
