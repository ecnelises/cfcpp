/* cf-test
purpose = "Heterogeneous constant arguments produce the requested integer values through a placeholder pack."
clauses = ["temp.arg.template", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<int... I> struct Sum {
  static constexpr int value = (0 + ... + I);
};
template<template<auto...> class A> using G = A<20, 22L>;
int main() { return G<Sum>::value; }
