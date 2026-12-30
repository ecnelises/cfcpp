/* cf-test
purpose = "Adjust an array of unknown bound before adding const."
clauses = ["temp.arg.template"]
mode = "run"
result = 42
*/
int objects[2] = {20, 22};
template<const int *P> struct Given {
  static int v() { return P[0] + P[1]; }
};
template<template<int P[]> class T> int get() { return T<objects>::v(); }
int main() { return get<Given>(); }
