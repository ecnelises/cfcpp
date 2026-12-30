/* cf-test
purpose = "Expand a function template pack into the narrower provided pack when the values are representable."
clauses = ["temp.arg.nontype", "temp.variadic"]
mode = "run"
result = 42
*/
template<class T, short... I> struct S {
  static constexpr int n = (0 + ... + I);
};
template<template<class U, U...> class C, long... I> int f() {
  return C<long, I...>::n;
}
int main() { return f<S, 20, 22>(); }
