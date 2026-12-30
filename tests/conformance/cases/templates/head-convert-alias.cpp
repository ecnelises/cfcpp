/* cf-test
purpose = "Compare the declared value type of a supplied alias before substituting its target."
clauses = ["temp.arg.template", "temp.alias"]
mode = "run"
result = 42
*/
template<unsigned N> struct Box {
  static constexpr unsigned value = N;
};
template<long N> using Label = Box<static_cast<unsigned>(N)>;
template<template<int> class C> using Apply = C<42>;
int main() { return Apply<Label>::value; }
