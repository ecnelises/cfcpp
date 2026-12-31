/* cf-test
purpose = "Apply an alias for the full member pointer type before matching its owner."
clauses = ["temp.deduct.type", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  T value;
};
template<template<class> class F, class T> using P = T F<T>::*;
template<template<class> class X, class T> int get(P<X, T> m) {
  return X<T>{42}.*m;
}
int main() { return get(&Box<int>::value); }
