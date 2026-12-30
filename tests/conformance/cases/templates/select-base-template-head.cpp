/* cf-test
purpose = "Choose the matching template template argument before deducing the value type."
clauses = ["temp.deduct.call", "temp.arg.template"]
mode = "run"
result = 42
*/
template<class> struct A {};
template<class> struct B {};
template<template<class> class K, class V> struct Base {};
struct D : Base<A, int>, Base<B, short> {};
template<template<class> class K, class V> int read(Base<K, V> *) {
  return 40 + sizeof(V);
}
int main() {
  D d;
  return read<B>(&d);
}
