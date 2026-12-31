/* cf-test
purpose = "Bind a const reference to a data member pointer of a class specialization."
clauses = ["dcl.mptr", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int choose(T X<T>::*const &m) {
  return X<T>{42}.*m;
}
int main() { return choose(&Box<int>::value); }
