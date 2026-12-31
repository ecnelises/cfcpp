/* cf-test
purpose = "Deduce through an ordinary pointer outside the member pointer."
clauses = ["dcl.mptr", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int choose(T X<T>::**m) {
  return X<T>{42}.*(*m);
}
int main() {
  auto p = &Box<int>::value;
  return choose(&p);
}
