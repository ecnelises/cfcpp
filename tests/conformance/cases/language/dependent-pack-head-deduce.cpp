/* cf-test
purpose = "Deduce a template with a fixed constant parameter through a dependent pack in a function parameter."
clauses = ["temp.arg.template", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class X, int I> struct Value {
  static constexpr int n = I;
};
template<template<class T, T...> class F> int call(F<long, 42> *) { return 42; }
int main() {
  Value<long, 42> v;
  return call(&v);
}
