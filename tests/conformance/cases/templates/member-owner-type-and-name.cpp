/* cf-test
purpose = "Use the same deduced type in the member type and in the class template argument."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class T> int choose(T X<T>::*m) {
  return X<T>{42}.*m;
}
int main() { return choose(&Box<int>::value); }
