/* cf-test
purpose = "Require a repeated template name to denote the same class template."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {
  T value;
};
namespace ns {
template<class> struct S {
  int m;
};
} // namespace ns
template<template<class> class X, class T>
int choose(int X<int>::*, int X<T>::*) {
  return 42;
}
int main() { return choose(&Box<int>::value, &ns::S<char>::m); } // cf-fail
