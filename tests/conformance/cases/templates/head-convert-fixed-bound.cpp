/* cf-test
purpose = "Adjust a fixed-size array before adding const."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
int objects[2] = {20, 22};
template<const int *P> struct Given {
  static int v() { return P[0] + P[1]; }
};
template<template<int P[2]> class T> int get() { return T<objects>::v(); }
int main() { return get<Given>(); }
