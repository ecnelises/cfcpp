/* cf-test
purpose = "Reject an actual argument that fails the supplied template constraint."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.template"
*/
template<long N>
  requires(N > 0)
struct X {};
template<template<int> class T> using A = T<0>; // cf-fail
int main() {
  A<X> t;
  return sizeof(t);
}
