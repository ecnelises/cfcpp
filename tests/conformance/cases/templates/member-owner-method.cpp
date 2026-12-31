/* cf-test
purpose = "Deduce the class template of a const member function and call through the pointer."
clauses = ["dcl.mptr", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
  T read() const { return value; }
};
template<template<class> class X, class T> int choose(T (X<T>::*m)() const) {
  return (X<T>{42}.*m)();
}
int main() { return choose(&Box<int>::read); }
