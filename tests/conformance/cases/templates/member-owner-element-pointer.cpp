/* cf-test
purpose = "Keep pointer operators belonging to the member type."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
  int constant;
  T *link;
};
int val = 42;
Box<int> b{0, 0, &val};
template<template<class> class X, class T> int choose(T *X<T>::*m) {
  return *(b.*m);
}
int main() { return choose(&Box<int>::link); }
