/* cf-test
purpose = "Convert a deduced member pointer to an access on its declaring object."
clauses = ["temp.deduct.type", "expr.mptr.oper"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
  int constant;
};
template<template<class> class X, class T> int choose(int X<T>::*p) {
  return X<T>{0, 42}.*p;
}
int main() { return choose(&Box<long>::constant); }
