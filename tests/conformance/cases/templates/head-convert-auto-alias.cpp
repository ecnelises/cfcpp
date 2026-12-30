/* cf-test
purpose = "Apply a supplied placeholder alias through a short parameter."
clauses = ["temp.arg.template", "temp.alias"]
mode = "run"
result = 42
*/
template<int> struct Box {
  static constexpr int k = 42;
};
template<auto N> using Key = Box<static_cast<int>(N)>;
template<template<short> class T> using A = T<9>;
int main() { return A<Key>::k; }
