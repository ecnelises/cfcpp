/* cf-test
purpose = "Deduce each class argument alongside a shared template name in a function parameter pack."
clauses = ["temp.deduct.type", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class X, class... T> int choose(T X<T>::*...p) {
  return int(sizeof...(p)) + 40;
}
int main() { return choose(&Box<int>::value, &Box<long>::value); }
