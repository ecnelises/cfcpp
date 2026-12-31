/* cf-test
purpose = "Preserve the pointer reference separately from the qualifiers of the member function."
clauses = ["dcl.mptr", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
  T read() const { return value; }
};
template<template<class> class X, class T>
int get(T (X<T>::*const &p)() const) {
  return (X<T>{42}.*p)();
}
int main() { return get(&Box<int>::read); }
